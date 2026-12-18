//---------------------------------------------------------------------------
// Charge controller of battery 14S Li-NMC: SYS (STM32G431) + PS (Huawei R4875G1)
// specification: task_cld.txt
//---------------------------------------------------------------------------
#include "system.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include "pins.h"
#include "gpio.h"
#include "clk.h"
#include "kbkey.h"
#include "flash.h"
#include "uart.h"
#include "nts.h"
#include "ssd1306.h"
#include "vis.h"
#include "appcfg.h"
#include "ps.h"
#include "chg.h"

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
// pins
#define LED_CONN_PORT GPIOB // led_CONN
#define LED_CONN_PIN  11

#define LED_ACTIVE_PORT GPIOB // led_Active
#define LED_ACTIVE_PIN  12

#define LED_FAIL_PORT GPIOB // led_Fail
#define LED_FAIL_PIN  13

#define BUZ_PORT GPIOB // buzzer with generator, transistor, active 1
#define BUZ_PIN  15

#define inEn_PORT GPIOA // menu enable jumper: GND - enabled
#define inEn_PIN  15

//---------------------------------------------------------------------------
// constants (task_cld.txt section 9)
#define BAT_CELLS      14
#define BAT_CELL_V0    3.0f  // Cbat = 0%
#define BAT_CELL_V100  4.2f  // Cbat = 100%

#define VIS_WORK_ADJ_TIME 3000 // ms, operative set point: applied after last key

// blink: frequency, Hz (100 / HZ must be integer) and ratio on : off
#define LED_READY_HZ   4
#define LED_READY_ON   1
#define LED_READY_OFF  2
#define LED_FAIL_HZ    4
#define LED_FAIL_ON    1
#define LED_FAIL_OFF   1
#define BUZ_FAIL_HZ    2
#define BUZ_FAIL_ON    1
#define BUZ_FAIL_OFF   2

#define BUZ_READY_BEEPS 3   // charge done: beeps
#define BUZ_READY_MS    100 // beep and pause

#define LED_CONN_FLASH_MS 30 // LED_CONN goes off for this time on received frame

#define FAN_HYST       3     // C, control by SYS ends at Tout < FanT1 - FAN_HYST
#define FAN_STEP       5     // %, duty is changed by this step at least
#define FAN_FAIL_RPM   1000  // fan fail: speed lower while PS has AC and fan target > 0
#define FAN_FAIL_S     10    // s

//---------------------------------------------------------------------------
// settings
cfg_t cfg;

const cfg_t cfg_default = {
  57.4f,  // v_full
  56.0f,  // v_norm
  45.0f,  // i_max
  30.0f,  // i_def
  2000.0f,// p_max
  1800.0f,// p_def
  5.0f,   // i_start
  2.0f,   // ramp_step
  2.0f,   // i_ready
  3.0f,   // i_ready_hyst
  44.0f,  // bat_vlo
  58.0f,  // bat_vhi
  190.0f, // gen_vlo
  250.0f, // gen_vhi
  46.0f,  // gen_flo
  58.0f,  // gen_fhi
  75.0f,  // ps_tmax

  2,      // ramp_period
  60,     // ready_time
  5,      // ps_timeout
  2,      // fd_ps
  5,      // fd_bat
  10,     // fd_gen

  CFG_VSEL_NORM, // v_sel
  CFG_REG_P,     // reg_mode
  1,             // sound
  1,             // fan_ctrl

  40,     // fan_t1
  55,     // fan_t2
  40,     // fan_dmin
  0       // crc
};

// crc must be the last 2 bytes of cfg_t
typedef char cfg_crc_chk[(offsetof(cfg_t, crc) == sizeof(cfg_t) - 2) ? 1 : -1];

static float cfg_ofl_v; // offline set points sent to PS (to write only changed)
static float cfg_ofl_i;

//---------------------------------------------------------------------------
void gpio_init(void)
{
//----------------------------------------
  gpio_clk_en(GPIOA);
  gpio_clk_en(GPIOB);
  gpio_clk_en(GPIOC);
  gpio_clk_en(GPIOF);
//----------------------------------------
// Outputs
  gpio_cfg(LED_CONN_PORT,   LED_CONN_PIN,   PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);
  gpio_cfg(LED_ACTIVE_PORT, LED_ACTIVE_PIN, PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);
  gpio_cfg(LED_FAIL_PORT,   LED_FAIL_PIN,   PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);
  gpio_cfg(BUZ_PORT,        BUZ_PIN,        PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);

  gpio_cfg(GPIOA, 10,   PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);  // CAN_DRV_PD -> 0
  pin_clr(GPIOA, 10);

  gpio_cfg(GPIOB, 8,   PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);  // monitor1
  gpio_cfg(GPIOB, 9,   PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH);  // monitor2
//----------------------------------------
// Inputs
  gpio_cfg(GPIOB, 0,   PIO_INPUT | PIO_IN_TYPE_PULLUP);  // dn
  gpio_cfg(GPIOB, 1,   PIO_INPUT | PIO_IN_TYPE_PULLUP);  // ent
  gpio_cfg(GPIOB, 2,   PIO_INPUT | PIO_IN_TYPE_PULLUP);  // up
  gpio_cfg(GPIOB, 14,  PIO_INPUT | PIO_IN_TYPE_PULLUP);  // esc

  gpio_cfg(inEn_PORT, inEn_PIN, PIO_INPUT | PIO_IN_TYPE_PULLUP);  // menu enable
  gpio_cfg(GPIOB, 3,  PIO_INPUT | PIO_IN_TYPE_PULLUP);  //
  gpio_cfg(GPIOB, 4,  PIO_INPUT | PIO_IN_TYPE_PULLUP);  //
//----------------------------------------
// Uart
  gpio_cfg(GPIOA, 2,  PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH | PIO_ALTERF_ALTER | 7<<PIO_ALTERF_NUM_POS); //
  gpio_cfg(GPIOA, 3,  PIO_INPUT  | PIO_IN_TYPE_PULLUP | PIO_ALTERF_ALTER | 7<<PIO_ALTERF_NUM_POS); //
//----------------------------------------
// I2C
  gpio_cfg(GPIOA, 8,  PIO_OUTPUT | PIO_OUT_TYPE_OPENDRAIN | PIO_OUT_SPEED_HIGH | PIO_ALTERF_ALTER  | 4<<PIO_ALTERF_NUM_POS); // SDA
  gpio_cfg(GPIOA, 9,  PIO_OUTPUT | PIO_OUT_TYPE_OPENDRAIN | PIO_OUT_SPEED_HIGH | PIO_ALTERF_ALTER  | 4<<PIO_ALTERF_NUM_POS); // SCL
//----------------------------------------
// CAN
  gpio_cfg(GPIOA, 11,  PIO_INPUT  | PIO_IN_TYPE_PULLUP | PIO_ALTERF_ALTER | 9<<PIO_ALTERF_NUM_POS); //  CAN_RX
  gpio_cfg(GPIOA, 12,  PIO_OUTPUT | PIO_OUT_TYPE_PUSHPULL | PIO_OUT_SPEED_HIGH | PIO_ALTERF_ALTER | 9<<PIO_ALTERF_NUM_POS); //CAN_TX
}

//---------------------------------------------------------------------------
// settings: flash
void cfg_save(void)
{
  while (flash_busy()) {};
  flash_write(0, &cfg, sizeof(cfg_t), FLASH_CHECK_CRC);
}

void cfg_init(void)
{
  flash_init(0, &cfg, (cfg_t*) &cfg_default, sizeof(cfg_t), FLASH_CHECK_CRC | FLASH_REWRITE);
  while (flash_busy()) {};

  cfg_ofl_v = cfg.v_norm;
  cfg_ofl_i = cfg.i_start;
}

static void cfg_write_offline(void)
{
  ps_write_offline(cfg.v_norm, cfg.i_start);
  cfg_ofl_v = cfg.v_norm;
  cfg_ofl_i = cfg.i_start;
}

// after change in menu: flash, offline set points of PS (only changed, task_cld.txt 8.4)
void cfg_pult_save(void)
{
  cfg_save();

  if ( (cfg.v_norm == cfg_ofl_v) && (cfg.i_start == cfg_ofl_i) ) return;

  if (ps_link()) cfg_write_offline(); // result - message from app_task
  else vis_message("No PS\nnot written", VIS_MSG_MS);
}

//---------------------------------------------------------------------------
// UART (debug, NTS protocol)
uint8_t rs_rx_buf[128];
uint8_t rs_tx_buf[128];
uart_t uart;
nts_t nts;

#pragma pack(push,1)
typedef struct {
  ps_tel_t tel;
  float set_v;
  float set_i;
  float iset;
  float pset;
  uint8_t link;
  uint8_t mode;
  uint8_t fails;
  uint8_t ready;
  uint8_t gen;     // generator is on
  uint8_t ofl;     // PS_OFL_xxx, result of offline write
  uint16_t seq;    // +1 on each telemetry packet of PS
  uint32_t rx_cnt; // CAN frames received
  uint8_t adj;     // 1 - operative set point is edited (keys of SYS or command 7), not applied yet
  uint8_t reg_mode;
  uint8_t psu_out; // PSU: 1 - output on
  uint8_t res;
  float adj_val;   // edited value: A (RegMode I) or W (RegMode P)
  uint16_t fan_rpm;
  uint8_t fan_set;  // %, requested by SYS, 0 - auto of PS
  uint8_t fan_tgt;  // %, target of PS
  uint8_t fan_min;  // %, minimal duty of PS
  uint8_t fan_fail; // 1 - fan is stopped
  uint8_t fan_ok;   // 1 - fan status is received
  uint8_t fan_res;
} monitor_t;
#pragma pack(pop)

#define NTS_MSG_LEN 48 // reply of commands 4, 6, 7, 8, 10: text, empty - ok

static const char* cfg_check_all(void);
static const char* cmd_new_dev(void);
static const char* cmd_factory_reset(void);
static const char* scr_adj_step(uint8_t up, uint8_t fast);
static uint8_t scr_adj_get(float* val);

static uint8_t fan_fail;

void uart_inst(void)
{
  uart.port = USART2;

  uart.dir_port = 0;
  uart.dir_pin  = 10;

  uart.rx_buf = rs_rx_buf;
  uart.rx_buf_size = sizeof(rs_rx_buf);

  uart.baude_rate = 115200;

  uart.bidir = 0;
  uart.parity = 0;
  uart.stops = 0;

  uart.rx_handler = 0;
  uart.tx_handler = 0;

  uart_init(&uart);
}

// echo
void nts_cm1(void)
{
  memcpy(&nts.tx_buf[4], &nts.rx_buf[2], 2);
  nts.tx_size = 2 + 4;
}

// monitor
void nts_cm2(void)
{
  monitor_t m;

  memcpy(&m.tel, &ps_tel, sizeof(ps_tel_t));
  m.set_v = ps_set_v;
  m.set_i = ps_set_i;
  m.iset = chg_get_iset();
  m.pset = chg_get_pset();
  m.link = ps_link();
  m.mode = chg_mode();
  m.fails = chg_fails();
  m.ready = chg_ready();
  m.gen = chg_gen();
  m.ofl = ps_offline_state();
  m.seq = ps_tel_seq();
  m.rx_cnt = ps_rx_cnt();
  m.adj = scr_adj_get(&m.adj_val);
  m.reg_mode = cfg.reg_mode;
  m.psu_out = chg_get_out();
  m.res = 0;
  m.fan_rpm = ps_fan.rpm;
  m.fan_set = (uint8_t) ps_fan.duty_set;
  m.fan_tgt = (uint8_t) ps_fan.duty_tgt;
  m.fan_min = (uint8_t) ps_fan.duty_min;
  m.fan_fail = fan_fail;
  m.fan_ok = ps_fan_ok();
  m.fan_res = 0;

  memcpy(&nts.tx_buf[2], &m, sizeof(monitor_t));
  nts.tx_size = 2 + sizeof(monitor_t);
}

// get_cfg
void nts_cm3(void)
{
  memcpy(&nts.tx_buf[2], &cfg, sizeof(cfg_t));
  nts.tx_size = 2 + sizeof(cfg_t);
}

static void nts_reply_msg(const char* msg)
{
  uint8_t n;

  memset(&nts.tx_buf[2], 0, NTS_MSG_LEN);
  if (msg)
  {
    for (n = 0; (n < NTS_MSG_LEN - 1) && msg[n]; n++) nts.tx_buf[2 + n] = (msg[n] == '\n') ? ' ' : msg[n];
  }
  nts.tx_size = 2 + NTS_MSG_LEN;
}

// set_cfg: check as in menu, save to flash, offline set points of PS if changed
void nts_cm4(void)
{
  cfg_t old;
  const char* e;

  if (nts.rx_size < (2 + sizeof(cfg_t))) { nts_set_error(&nts, NTS_ERR_LEN); return; }

  memcpy(&old, &cfg, sizeof(cfg_t));
  memcpy(&cfg, &nts.rx_buf[2], sizeof(cfg_t));
  cfg.crc = old.crc;

  e = cfg_check_all();
  if (e) memcpy(&cfg, &old, sizeof(cfg_t));
  else if (memcmp(&cfg, &old, sizeof(cfg_t))) cfg_pult_save();

  nts_reply_msg(e);
}

// save_cfg
void nts_cm5(void)
{
  cfg_save();
  nts.tx_size = 2 + 2;
}

// factory reset
void nts_cm6(void)
{
  cmd_factory_reset();
  nts_reply_msg(0);
}

// keys UP / DN of operative set point (as keys of SYS): uint8 key (1 - up, 2 - down), uint8 fast
void nts_cm7(void)
{
  if (nts.rx_size < (2 + 2)) { nts_set_error(&nts, NTS_ERR_LEN); return; }
  nts_reply_msg(scr_adj_step(nts.rx_buf[2] == 1, nts.rx_buf[3] != 0));
}

// service: frame to PS: uint32 id, 8 bytes data
void nts_cm11(void)
{
  uint32_t id;

  if (nts.rx_size < (2 + 12)) { nts_set_error(&nts, NTS_ERR_LEN); return; }
  memcpy(&id, &nts.rx_buf[2], 4);
  ps_raw_send(id, &nts.rx_buf[6]);
  nts.tx_size = 2 + 2;
}

// service: answers of PS after command 11: uint8 count, 3 bytes reserved, PS_RAW_NUM x (uint32 id, 8 bytes)
void nts_cm12(void)
{
  ps_raw_t r[PS_RAW_NUM];
  uint8_t n;

  n = ps_raw_get(r);
  memset(&nts.tx_buf[2], 0, 4);
  nts.tx_buf[2] = n;
  memcpy(&nts.tx_buf[6], r, sizeof(r));
  nts.tx_size = 2 + 4 + sizeof(r);
}

// fail reset
void nts_cm8(void)
{
  if (chg_mode() != CHG_MODE_FAIL) { nts_reply_msg("Not in FAIL"); return; }
  chg_fail_reset();
  nts_reply_msg(0);
}

// new device: offline set points to PS, result - monitor.ofl
void nts_cm10(void)
{
  if (ps_link() == 0) { nts_reply_msg("No PS"); return; }
  cmd_new_dev();
  nts_reply_msg(0);
}

// get_build
void nts_cm9(void)
{
  static const char build_str[] = __DATE__ " " __TIME__;

  memcpy(&nts.tx_buf[2], build_str, sizeof(build_str));
  nts.tx_size = 2 + sizeof(build_str);
}

void nts_inst(void)
{
  nts.uart = &uart;

  nts.rx_handler = 0;
  nts.tx_handler = 0;

  nts.addr = 1;
  nts.crc_cfg = NTS_CRC_16;
  nts.ack_cfg = NTS_ACK_SEPARATE;
  nts.tx_buf = rs_tx_buf;
  nts.rx_buf = rs_rx_buf;

  nts_init(&nts);
  nts_add_cmd(&nts, 1, nts_cm1);
  nts_add_cmd(&nts, 2, nts_cm2);
  nts_add_cmd(&nts, 3, nts_cm3);
  nts_add_cmd(&nts, 4, nts_cm4);
  nts_add_cmd(&nts, 5, nts_cm5);
  nts_add_cmd(&nts, 6, nts_cm6);
  nts_add_cmd(&nts, 7, nts_cm7);
  nts_add_cmd(&nts, 8, nts_cm8);
  nts_add_cmd(&nts, 9, nts_cm9);
  nts_add_cmd(&nts, 10, nts_cm10);
  nts_add_cmd(&nts, 11, nts_cm11);
  nts_add_cmd(&nts, 12, nts_cm12);
}

//---------------------------------------------------------------------------
// keyboard
void kb_up(uint32_t press)
{
  if (press == KB_UNPRESS) { vis_set_key(0, 0); return; }
  if (press == KB_PRESS) { vis_set_key(VIS_KB_UP, 0); return; }
  if (press == KB_CLICK_PRESS) vis_set_key(VIS_KB_UP, 1);
}

void kb_dn(uint32_t press)
{
  if (press == KB_UNPRESS) { vis_set_key(0, 0); return; }
  if (press == KB_PRESS) { vis_set_key(VIS_KB_DN, 0); return; }
  if (press == KB_CLICK_PRESS) vis_set_key(VIS_KB_DN, 1);
}

void kb_ent(uint32_t press)
{
  if (press == KB_PRESS) vis_set_key(VIS_KB_ENT, 0);
}

void kb_esc(uint32_t press)
{
  if (press == KB_PRESS) vis_set_key(VIS_KB_ESC, 0);
}

#define KB_NUM 4

const kb_cfg_t kb_handlers[KB_NUM] =
{
  {&kb_up, KB_CLH_CLICK},
  {&kb_dn, KB_CLH_CLICK},
  {&kb_ent, KB_CLH_NON},
  {&kb_esc, KB_CLH_NON}
};

const din_ports_t io_keys_ports[KB_NUM] =
{
  { &GPIOB->IDR, 1<<2,  1}, // inverted //up
  { &GPIOB->IDR, 1<<0,  1}, // inverted //dn
  { &GPIOB->IDR, 1<<1,  1}, // inverted //ent
  { &GPIOB->IDR, 1<<14, 1}  // inverted //esc
};

din_t* kb_states;
kbp_t kb_cfg;

//---------------------------------------------------------------------------
// menu (task_cld.txt section 8)
// VIS_F(caption, var, min, max, dp, fast_inc, check): min/max in raw units (dp=1 -> 575 = 57.5)

static const char* const vis_txt_off_on[] = {"Off", "On"};
static const char* const vis_txt_vsel[]   = {"Norm", "Full"};
static const char* const vis_txt_reg[]    = {"I (current)", "P (power)", "PSU"};
static const char* const vis_txt_fan[]    = {"PS (auto)", "SYS"};
static const char* const vis_txt_no_yes[] = {"No", "Yes"};

static const char* chk(const vis_menu_t* m, int32_t r, uint8_t ok_lt, uint8_t strict, float lim, const char* msg)
{
  float v;

  v = vis_raw_to_float(m, r);

  if (ok_lt)
  {
    if (strict) return (v < lim) ? 0 : msg;
    return (v <= lim) ? 0 : msg;
  }
  if (strict) return (v > lim) ? 0 : msg;
  return (v >= lim) ? 0 : msg;
}

#define CHK_LT(lim, msg) chk(m, r, 1, 1, lim, msg) // value < lim
#define CHK_LE(lim, msg) chk(m, r, 1, 0, lim, msg) // value <= lim
#define CHK_GT(lim, msg) chk(m, r, 0, 1, lim, msg) // value > lim
#define CHK_GE(lim, msg) chk(m, r, 0, 0, lim, msg) // value >= lim

// BatVlo < Vnorm <= Vfull < BatVhi; RegMode PSU: Vnorm is not checked (task_cld.txt 8.3)
static uint8_t chk_psu(void)
{
  return cfg.reg_mode == CFG_REG_PSU;
}
static const char* chk_v_full(const vis_menu_t* m, int32_t r)
{
  const char* s = chk_psu() ? 0 : CHK_GE(cfg.v_norm, "Must be >=\nVnorm");
  return s ? s : CHK_LT(cfg.bat_vhi, "Must be <\nBatVhi");
}
static const char* chk_v_norm(const vis_menu_t* m, int32_t r)
{
  const char* s;

  if (chk_psu()) return 0;
  s = CHK_LE(cfg.v_full, "Must be <=\nVfull");
  return s ? s : CHK_GT(cfg.bat_vlo, "Must be >\nBatVlo");
}
static const char* chk_bat_vlo(const vis_menu_t* m, int32_t r) { return chk_psu() ? 0 : CHK_LT(cfg.v_norm, "Must be <\nVnorm"); }

// RegMode I / P: Vnorm must be valid for charge
static const char* chk_reg_mode(const vis_menu_t* m, int32_t r)
{
  if (r == CFG_REG_PSU) return 0;
  if (cfg.v_norm > cfg.v_full) return "Vnorm must\nbe <= Vfull";
  if (cfg.v_norm <= cfg.bat_vlo) return "Vnorm must\nbe > BatVlo";
  return 0;
}
static const char* chk_bat_vhi(const vis_menu_t* m, int32_t r) { return CHK_GT(cfg.v_full, "Must be >\nVfull"); }

// Istart <= Imax, Idef <= Imax
static const char* chk_i_max(const vis_menu_t* m, int32_t r)
{
  const char* s = CHK_GE(cfg.i_start, "Must be >=\nIstart");
  return s ? s : CHK_GE(cfg.i_def, "Must be >=\nIdef");
}
static const char* chk_i_def(const vis_menu_t* m, int32_t r)   { return CHK_LE(cfg.i_max, "Must be <=\nImax"); }
static const char* chk_i_start(const vis_menu_t* m, int32_t r) { return CHK_LE(cfg.i_max, "Must be <=\nImax"); }

// Pdef <= Pmax
static const char* chk_p_max(const vis_menu_t* m, int32_t r) { return CHK_GE(cfg.p_def, "Must be >=\nPdef"); }
static const char* chk_p_def(const vis_menu_t* m, int32_t r) { return CHK_LE(cfg.p_max, "Must be <=\nPmax"); }

// GenVlo < GenVhi, GenFlo < GenFhi
static const char* chk_gen_vlo(const vis_menu_t* m, int32_t r) { return CHK_LT(cfg.gen_vhi, "Must be <\nGenVhi"); }
static const char* chk_gen_vhi(const vis_menu_t* m, int32_t r) { return CHK_GT(cfg.gen_vlo, "Must be >\nGenVlo"); }
static const char* chk_gen_flo(const vis_menu_t* m, int32_t r) { return CHK_LT(cfg.gen_fhi, "Must be <\nGenFhi"); }
static const char* chk_gen_fhi(const vis_menu_t* m, int32_t r) { return CHK_GT(cfg.gen_flo, "Must be >\nGenFlo"); }

// FanT1 < FanT2
static const char* chk_fan_t1(const vis_menu_t* m, int32_t r) { return CHK_LT(cfg.fan_t2, "Must be <\nFanT2"); }
static const char* chk_fan_t2(const vis_menu_t* m, int32_t r) { return CHK_GT(cfg.fan_t1, "Must be >\nFanT1"); }

static const char* cmd_new_dev(void)
{
  if (ps_link() == 0) return "No PS\nnot written";
  cfg_write_offline(); // result - message from app_task
  return "Writing\nto PS...";
}

static const char* cmd_factory_reset(void)
{
  memcpy(&cfg, &cfg_default, sizeof(cfg_t));
  cfg_pult_save();
  return "Defaults\nloaded";
}

static const vis_menu_t vis_items_chg[] = {
  VIS_F("Vfull, V",      cfg.v_full,       480, 585,  1, 10,  chk_v_full),
  VIS_F("Vnorm, V",      cfg.v_norm,       480, 585,  1, 10,  chk_v_norm),
  VIS_LIST("Vsel",       cfg.v_sel,        vis_txt_vsel, 0),
  VIS_LIST("RegMode",    cfg.reg_mode,     vis_txt_reg,  chk_reg_mode),
  VIS_F("Imax, A",       cfg.i_max,        10,  750,  1, 10,  chk_i_max),
  VIS_F("Idef, A",       cfg.i_def,        0,   750,  1, 10,  chk_i_def),
  VIS_F("Pmax, W",       cfg.p_max,        100, 4000, 0, 100, chk_p_max),
  VIS_F("Pdef, W",       cfg.p_def,        0,   4000, 0, 100, chk_p_def),
  VIS_F("Istart, A",     cfg.i_start,      0,   200,  1, 10,  chk_i_start),
  VIS_F("RampStep, A",   cfg.ramp_step,    1,   200,  1, 10,  0),
  VIS_U16("RampPeriod, s", cfg.ramp_period, 1,  60,   0, 10,  0),
  VIS_F("Iready, A",     cfg.i_ready,      5,   200,  1, 10,  0),
  VIS_F("IreadyHyst, A", cfg.i_ready_hyst, 5,   200,  1, 10,  0),
  VIS_U16("ReadyTime, s",  cfg.ready_time, 5,   600,  0, 10,  0),
};

static const vis_menu_t vis_items_bat[] = {
  VIS_F("BatVlo, V",     cfg.bat_vlo,      400, 560,  1, 10,  chk_bat_vlo),
  VIS_F("BatVhi, V",     cfg.bat_vhi,      500, 590,  1, 10,  chk_bat_vhi),
};

static const vis_menu_t vis_items_gen[] = {
  VIS_F("GenVlo, V",     cfg.gen_vlo,      100, 240,  0, 10,  chk_gen_vlo),
  VIS_F("GenVhi, V",     cfg.gen_vhi,      220, 300,  0, 10,  chk_gen_vhi),
  VIS_F("GenFlo, Hz",    cfg.gen_flo,      400, 500,  1, 10,  chk_gen_flo),
  VIS_F("GenFhi, Hz",    cfg.gen_fhi,      500, 600,  1, 10,  chk_gen_fhi),
};

static const vis_menu_t vis_items_sys[] = {
  VIS_LIST("Sound",          cfg.sound,      vis_txt_off_on, 0),
  VIS_F("PsTmax, C",         cfg.ps_tmax,    40, 100, 0, 10, 0),
  VIS_U16("PsTimeout, s",    cfg.ps_timeout, 2,  60,  0, 10, 0),
  VIS_U16("FailDelayPs, s",  cfg.fd_ps,      0,  60,  0, 10, 0),
  VIS_U16("FailDelayBat,s",  cfg.fd_bat,     0,  60,  0, 10, 0),
  VIS_U16("FailDelayGen,s",  cfg.fd_gen,     0,  60,  0, 10, 0),
  VIS_LIST("FanCtrl",        cfg.fan_ctrl,   vis_txt_fan, 0),
  VIS_U16("FanT1, C",        cfg.fan_t1,     20, 80,  0, 5,  chk_fan_t1),
  VIS_U16("FanT2, C",        cfg.fan_t2,     25, 90,  0, 5,  chk_fan_t2),
  VIS_U16("FanDmin, %",      cfg.fan_dmin,   15, 100, 0, 10, 0),
};

static const vis_menu_t vis_items_info[] = {
  VIS_RO_F("Gen U, V",    ps_tel.in_v,  0),
  VIS_RO_F("Gen F, Hz",   ps_tel.in_f,  1),
  VIS_RO_F("Gen I, A",    ps_tel.in_i,  1),
  VIS_RO_F("Gen P, W",    ps_tel.in_p,  0),
  VIS_RO_F("Out U, V",    ps_tel.out_v, 1),
  VIS_RO_F("Out I, A",    ps_tel.out_i, 1),
  VIS_RO_F("Out P, W",    ps_tel.out_p, 0),
  VIS_RO_F("I limit, A",  ps_tel.i_lim, 1),
  VIS_RO_F("Set U, V",    ps_set_v,     1),
  VIS_RO_F("Set I, A",    ps_set_i,     1),
  VIS_RO_F("T in, C",     ps_tel.t_in,  0),
  VIS_RO_F("T out, C",    ps_tel.t_out, 0),
  VIS_RO_F("Eff, %",      ps_tel.eff,   1),
  VIS_RO_U16("Fan, rpm",  ps_fan.rpm,      0),
  VIS_RO_U16("Fan set, %",ps_fan.duty_set, 0),
  VIS_RO_U16("Fan tgt, %",ps_fan.duty_tgt, 0),
  VIS_RO_LIST("Fan fail", fan_fail, vis_txt_no_yes),
  VIS_RO_I32("Status",    ps_tel.status, 0),
  VIS_RO_I32("Hours",     ps_tel.hours,  0),
};

static const vis_group_t vis_grp_chg  = VIS_GRP("CHARGE", vis_items_chg);
static const vis_group_t vis_grp_bat  = VIS_GRP("BAT", vis_items_bat);
static const vis_group_t vis_grp_gen  = VIS_GRP("GEN", vis_items_gen);
static const vis_group_t vis_grp_sys  = VIS_GRP("SYS", vis_items_sys);
static const vis_group_t vis_grp_info = VIS_GRP("INFO", vis_items_info);

static const vis_menu_t vis_items_root[] = {
  VIS_GROUP("Charge",        vis_grp_chg),
  VIS_GROUP("Battery",       vis_grp_bat),
  VIS_GROUP("Generator",     vis_grp_gen),
  VIS_GROUP("System",        vis_grp_sys),
  VIS_GROUP("Info",          vis_grp_info),
  VIS_CMD("New device",      cmd_new_dev, 1),
  VIS_CMD("Factory reset",   cmd_factory_reset, 1),
};

static const vis_group_t vis_grp_root = VIS_GRP("MENU", vis_items_root);

//---------------------------------------------------------------------------
// screens (task_cld.txt 7.1): 16 chars x 4 rows, char 8 x 16 pixels
#define SCR_X_VAL_END 88  // value is right aligned, last char in column 10
#define SCR_X_UNIT    96  // column 12
#define SCR_X_STATE   120 // column 15

#define SCR_CHAR_CHECK 0xFA // check mark

static uint8_t scr_blink;    // 1/0, 200 ms
static uint8_t scr_spin;     // 0..3
static uint8_t scr_div;

static uint8_t adj_on;       // operative set point is edited
static int32_t adj_raw;      // I: A*10, P: W
static uint32_t adj_time;

static int32_t scr_round(float v)
{
  return (int32_t) ((v >= 0.0f) ? (v + 0.5f) : (v - 0.5f));
}

static void scr_fmt(char* s, float v, uint8_t dp)
{
  int32_t r;

  if (dp == 0) { sprintf(s, "%ld", (long) scr_round(v)); return; }

  r = scr_round(v * 10.0f);
  sprintf(s, "%s%ld.%ld", (r < 0) ? "-" : "", (long) (labs(r) / 10), (long) (labs(r) % 10));
}

// check of all settings (from NTS) by menu tables: range and check functions of items
static int32_t cfg_item_raw(const vis_menu_t* m, uint8_t* bad)
{
  float f;
  uint8_t n;

  *bad = 0;
  if (m->typ == VIS_ITM_U16) return *(uint16_t*) m->value;
  if (m->typ == VIS_ITM_LIST) return *(uint8_t*) m->value;

  f = *(float*) m->value;
  if ( (f != f) || (f > 1.0e6f) || (f < -1.0e6f) ) { *bad = 1; return 0; }
  for (n = 0; n < m->dp; n++) f *= 10.0f;
  return scr_round(f);
}

static const char* cfg_check_all(void)
{
  static char msg[NTS_MSG_LEN];
  char s1[12];
  char s2[12];
  const vis_group_t* g;
  const vis_menu_t* m;
  const char* e;
  int32_t r;
  uint8_t bad;
  uint8_t i;
  uint8_t j;

  for (i = 0; i < vis_grp_root.size; i++)
  {
    if (vis_grp_root.items[i].typ != VIS_ITM_GROUP) continue;
    g = vis_grp_root.items[i].group;

    for (j = 0; j < g->size; j++)
    {
      m = &g->items[j];
      if (m->flags & VIS_FL_RO) continue;
      if ( ((uint8_t*) m->value < (uint8_t*) &cfg) || ((uint8_t*) m->value >= (uint8_t*) &cfg + sizeof(cfg_t)) ) continue;

      r = cfg_item_raw(m, &bad);
      if ( bad || (r < m->min) || (r > m->max) )
      {
        scr_fmt(s1, vis_raw_to_float(m, m->min), m->dp);
        scr_fmt(s2, vis_raw_to_float(m, m->max), m->dp);
        snprintf(msg, sizeof(msg), "%s: range %s..%s", m->caption, s1, s2);
        return msg;
      }

      if (m->check == 0) continue;
      e = m->check(m, r);
      if (e)
      {
        snprintf(msg, sizeof(msg), "%s: %s", m->caption, e);
        return msg;
      }
    }
  }
  return 0;
}

static void scr_row(uint8_t row, const char* label, const char* val, const char* unit, uint8_t inv)
{
  int16_t y;
  int16_t x;

  y = row * 16;
  oled_put_str_xy((char*) label, 0, y);

  x = SCR_X_VAL_END - (int16_t) strlen(val) * 8;
  if (inv) vis_put_str_inv(val, x, y);
  else oled_put_str_xy((char*) val, x, y);

  oled_put_str_xy((char*) unit, SCR_X_UNIT, y);
}

static uint8_t scr_cbat(float v)
{
  float c;

  c = (v / BAT_CELLS - BAT_CELL_V0) / (BAT_CELL_V100 - BAT_CELL_V0) * 100.0f;
  if (c < 0.0f) c = 0.0f;
  if (c > 100.0f) c = 100.0f;
  return (uint8_t) (c + 0.5f);
}

// operative set point (task_cld.txt 5.5): step from keys of SYS or command 7 of NTS
static const char* scr_adj_step(uint8_t up, uint8_t fast)
{
  int32_t step;
  int32_t max;

  if (chg_mode() != CHG_MODE_WORK) return "Not in WORK";

  if (cfg.reg_mode == CFG_REG_I)
  {
    if (adj_on == 0) adj_raw = scr_round(chg_get_iset() * 10.0f);
    step = fast ? 10 : 1;          // 1.0 / 0.1 A
    max = scr_round(cfg.i_max * 10.0f);
  } else
  {
    if (adj_on == 0) adj_raw = scr_round(chg_get_pset());
    step = fast ? 100 : 10;        // 100 / 10 W
    max = scr_round(cfg.p_max);
  }

  if (up) adj_raw += step; else adj_raw -= step;
  if (adj_raw > max) adj_raw = max;
  if (adj_raw < 0) adj_raw = 0;

  adj_on = 1;
  adj_time = tick_get_count();
  return 0;
}

static uint8_t scr_adj_get(float* val)
{
  *val = (cfg.reg_mode == CFG_REG_I) ? (float) adj_raw / 10.0f : (float) adj_raw;
  return adj_on;
}

static void scr_adj_keys(void)
{
  uint8_t key;

  if (chg_mode() != CHG_MODE_WORK) { adj_on = 0; return; }

  key = vis_get_key();

  if ( (key == VIS_KB_UP) || (key == VIS_KB_DN) )
  {
    scr_adj_step(key == VIS_KB_UP, vis_get_key_click());
    return;
  }

  if (adj_on && ((tick_get_count() - adj_time) >= (uint32_t) VIS_WORK_ADJ_TIME * 1000))
  {
    adj_on = 0;
    if (cfg.reg_mode == CFG_REG_I) chg_set_iset((float) adj_raw / 10.0f);
    else chg_set_pset((float) adj_raw);
  }
}

// WAIT: link with PS, generator is off
static void scr_wait(void)
{
  char s[24];

  if (ps_link() == 0) // after power on, before PS NO LINK
  {
    oled_put_str_xy("No PS", 0, 0);
    scr_row(1, "Vbat", "--.-", "V", 0);
    scr_row(2, "Cbat", "--", "%", 0);
    return;
  }

  scr_fmt(s, ps_tel.out_v, 1);
  scr_row(0, "Vbat", s, "V", 0);

  scr_fmt(s, ps_tel.out_i, 1);
  scr_row(1, "Ibat", s, "A", 0);

  sprintf(s, "%u", (unsigned) scr_cbat(ps_tel.out_v));
  scr_row(2, "Cbat", s, "%", 0);

  if (ps_tel.in_v >= GEN_ON_V) oled_put_str_xy("GEN start", 0, 48);
  else oled_put_str_xy("No GEN", 0, 48);
}

static void scr_work(void)
{
  char s[24];
  uint8_t inv;

  scr_fmt(s, ps_tel.out_v, 1);
  scr_row(0, "Vbat", s, "V", 0);

  inv = adj_on && (cfg.reg_mode == CFG_REG_I);
  if (inv) scr_fmt(s, (float) adj_raw / 10.0f, 1); else scr_fmt(s, ps_tel.out_i, 1);
  scr_row(1, inv ? "Iset" : "Ibat", s, "A", inv);

  inv = adj_on && (cfg.reg_mode == CFG_REG_P);
  if (inv) scr_fmt(s, (float) adj_raw, 0); else scr_fmt(s, ps_tel.out_p, 0);
  scr_row(2, inv ? "Pset" : "Pbat", s, "W", inv);

  sprintf(s, "%u", (unsigned) scr_cbat(ps_tel.out_v));
  scr_row(3, "Cbat", s, "%", 0);

  if (chg_ready())
  {
    if (scr_blink) { s[0] = SCR_CHAR_CHECK; s[1] = 0; oled_put_str_xy(s, SCR_X_STATE, 48); }
  } else
  {
    s[0] = "|/-\\"[scr_spin]; s[1] = 0;
    oled_put_str_xy(s, SCR_X_STATE, 48);
  }
}

// PSU (task_cld.txt 12.6)
static void scr_psu(void)
{
  char s[24];

  if (vis_get_key() == VIS_KB_ENT) chg_toggle_out();

  oled_put_str_xy(chg_get_out() ? "PSU on" : "PSU off", 0, 0);

  if (ps_link() == 0)
  {
    oled_put_str_xy("No PS", 128 - 5 * 8, 0);
    scr_row(1, "Vout", "--.-", "V", 0);
    scr_row(2, "Iout", "--.-", "A", 0);
    scr_row(3, "Pout", "--", "W", 0);
    return;
  }

  scr_fmt(s, ps_tel.out_v, 1);
  scr_row(1, "Vout", s, "V", 0);

  scr_fmt(s, ps_tel.out_i, 1);
  scr_row(2, "Iout", s, "A", 0);

  scr_fmt(s, ps_tel.out_p, 0);
  scr_row(3, "Pout", s, "W", 0);
}

// h_wk of vis: WAIT, WORK and PSU
void scr_work_proc(void)
{
  if (++scr_div >= (VIS_FRAME_HZ / 5)) // 200 ms
  {
    scr_div = 0;
    scr_blink = ! scr_blink;
    scr_spin = (scr_spin + 1) & 3;
  }

  scr_adj_keys();

  if (chg_mode() == CHG_MODE_PSU) scr_psu();
  else if (chg_mode() == CHG_MODE_WORK) scr_work();
  else scr_wait();
}

// h_fl of vis: FAIL
void scr_fail_proc(void)
{
  char s[24];
  uint8_t n;

  adj_on = 0;

  if (vis_get_key() == VIS_KB_ESC)
  {
    chg_fail_reset();
    vis_set_fail(0);
  }

  oled_put_str_xy("FAIL", 0, 0);
  n = chg_fail_count();
  if (n > 1)
  {
    sprintf(s, "(%u)", (unsigned) n);
    oled_put_str_xy(s, 128 - (int16_t) strlen(s) * 8, 0);
  }
  oled_put_str_xy((char*) chg_fail_text(), 0, 16);
  if ( (ps_link() == 0) && ((chg_fails() & CHG_F_NO_LINK) == 0) ) oled_put_str_xy("No PS", 0, 32);
  oled_put_str_xy("ESC - reset", 0, 48);
}

void vis_inst(void)
{
  kb_cfg.din_port = (void*) io_keys_ports;
  kb_cfg.din_size = KB_NUM;
  kb_cfg.din_const = 20;

  kb_cfg.kb_cfg = (void*) kb_handlers;
  kb_cfg.kb_size = KB_NUM;
  kb_cfg.kb_click_const = 8;
  kb_cfg.kb_hold_const = 60;

  kb_states = kb_init(&kb_cfg);

  vis_init(I2C2, &vis_grp_root, scr_work_proc, scr_fail_proc, cfg_pult_save);
  vis_set_menu_en(pin_read(inEn_PORT, inEn_PIN) ? 0 : 1);
}

//---------------------------------------------------------------------------
// LEDs, buzzer, menu jumper, messages (task_cld.txt 7.3, 7.4), 100 Hz
static uint32_t app_tick;      // 10 ms
static uint32_t app_rx_prev;
static uint8_t app_conn_off;   // ticks
static uint8_t app_beep;       // ticks of ready beeps left
static uint8_t app_ofl_prev;

static uint8_t app_blink(uint8_t hz, uint8_t on, uint8_t off)
{
  uint32_t period;

  period = 100 / hz;
  return (app_tick % period) < (period * on / (on + off));
}

static void app_pin(GPIO_TypeDef* port, uint8_t pin, uint8_t on)
{
  if (on) pin_set(port, pin); else pin_clr(port, pin);
}

// fan of PS (task_cld.txt 5.7), 1 Hz
static uint8_t fan_on;      // control by SYS is active (Tout >= FanT1)
static uint8_t fan_duty;
static uint8_t fan_fail_s;

static void fan_proc(void)
{
  float t;
  float d;
  uint8_t ac;
  uint8_t n;

  ac = ps_link() && (ps_tel.in_v >= GEN_ON_V);

  if ( (cfg.fan_ctrl == 0) || (ac == 0) )
  {
    fan_on = 0;
    fan_duty = 0;
  } else
  {
    t = ps_tel.t_out;
    if (t >= (float) cfg.fan_t1) fan_on = 1;
    if (t < (float) cfg.fan_t1 - FAN_HYST) fan_on = 0;

    if (fan_on == 0) fan_duty = 0;
    else
    {
      d = (float) cfg.fan_dmin;
      if (cfg.fan_t2 > cfg.fan_t1) d += (100.0f - d) * (t - (float) cfg.fan_t1) / (float) (cfg.fan_t2 - cfg.fan_t1);
      if (d < (float) cfg.fan_dmin) d = (float) cfg.fan_dmin;
      if (ps_fan_ok() && (d < (float) ps_fan.duty_min)) d = (float) ps_fan.duty_min; // less than minimum -> error of PS
      if (d > 100.0f) d = 100.0f;
      n = (uint8_t) (d + 0.5f);

      if ( (fan_duty == 0) || (n == 100) || (n == cfg.fan_dmin) ||
           ((n >= fan_duty + FAN_STEP) || (n + FAN_STEP <= fan_duty)) ) fan_duty = n;
    }
  }

  ps_fan_set(fan_duty);

  if ( ac && ps_fan_ok() && ((ps_fan.duty_tgt > 0) || (ps_fan.duty_min > 0)) && (ps_fan.rpm < FAN_FAIL_RPM) )
  {
    if (fan_fail_s < FAN_FAIL_S) fan_fail_s++;
    if ( (fan_fail_s >= FAN_FAIL_S) && (fan_fail == 0) )
    {
      fan_fail = 1;
      vis_message("PS fan\nstopped!", VIS_MSG_MS);
    }
  } else
  {
    fan_fail_s = 0;
    fan_fail = 0;
  }
}

void app_task(uint32_t tag)
{
  uint8_t mode;
  uint8_t link;
  uint8_t buz;
  uint8_t st;
  uint32_t rx;

  app_tick++;
  chg_set_menu(vis_in_menu());
  mode = chg_mode();
  link = ps_link();

  vis_set_fail(mode == CHG_MODE_FAIL);

  if ( (app_tick % 10) == 0 ) vis_set_menu_en(pin_read(inEn_PORT, inEn_PIN) ? 0 : 1);
  if ( (app_tick % 100) == 0 ) fan_proc();

  // LED_CONN: on while link, short off on received frame
  rx = ps_rx_cnt();
  if (rx != app_rx_prev) { app_rx_prev = rx; app_conn_off = LED_CONN_FLASH_MS / 10; }
  if (app_conn_off) app_conn_off--;
  app_pin(LED_CONN_PORT, LED_CONN_PIN, link && (app_conn_off == 0));

  // LED_ACTIVE: charge - on, done - blink; PSU - on while link and AC
  if (mode == CHG_MODE_PSU) app_pin(LED_ACTIVE_PORT, LED_ACTIVE_PIN, chg_get_out() && link && (ps_tel.in_v >= GEN_ON_V));
  else if (mode == CHG_MODE_WORK) app_pin(LED_ACTIVE_PORT, LED_ACTIVE_PIN, chg_ready() ? app_blink(LED_READY_HZ, LED_READY_ON, LED_READY_OFF) : 1);
  else app_pin(LED_ACTIVE_PORT, LED_ACTIVE_PIN, 0);

  // LED_FAIL
  app_pin(LED_FAIL_PORT, LED_FAIL_PIN, (mode == CHG_MODE_FAIL) && app_blink(LED_FAIL_HZ, LED_FAIL_ON, LED_FAIL_OFF));

  // buzzer
  if (chg_ready_event()) app_beep = BUZ_READY_BEEPS * 2 * (BUZ_READY_MS / 10);

  buz = 0;
  if (app_beep)
  {
    app_beep--;
    buz = ( (app_beep / (BUZ_READY_MS / 10)) & 1 ) != 0;
  }
  if (mode == CHG_MODE_FAIL) buz = app_blink(BUZ_FAIL_HZ, BUZ_FAIL_ON, BUZ_FAIL_OFF);
  app_pin(BUZ_PORT, BUZ_PIN, buz && cfg.sound);

  // result of offline write to PS
  st = ps_offline_state();
  if (st != app_ofl_prev)
  {
    app_ofl_prev = st;
    if (st == PS_OFL_OK) vis_message("PS offline\nwritten", VIS_MSG_MS);
    if (st == PS_OFL_FAIL) vis_message("PS no answer\nnot written", VIS_MSG_MS);
  }
}

//---------------------------------------------------------------------------
void app_init(void)
{
  gpio_init();

  uart_inst();
  nts_inst();

  cfg_init();

  ps_init();
  chg_init();

  vis_inst();

  st_add_task(app_task, SYS_STF_100Hz);
}

void sysErrHandler(uint32_t err)
{
  while (1) {};
}

#ifdef __cplusplus
}
#endif // __cplusplus

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
