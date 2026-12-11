//---------------------------------------------------------------------------
// Huawei R4875G1 power supply (PS) over CAN (see R4875_DOC.TXT)
//---------------------------------------------------------------------------
#include "system.h"
#include <string.h>
#include "can_drv.h"
#include "ps.h"
//---------------------------------------------------------------------------
#define PS_ID_TEL_REQ  0x108040FE // telemetry request (broadcast)
#define PS_ID_TEL_RSP  0x1081407E // telemetry answer: ...7F, last frame of packet ...7E
#define PS_ID_SET      0x108180FE // write of register, PS 1
#define PS_ID_SET_ACK  0x1081807E // echo of write
#define PS_ID_GET      0x108182FE // read of status register, PS 1
#define PS_ID_GET_RSP  0x1081827E

#define PS_REG_V_ONLINE  0x00
#define PS_REG_V_OFFLINE 0x01
#define PS_REG_I_ONLINE  0x03
#define PS_REG_I_OFFLINE 0x04
#define PS_REG_FAN_DUTY  0x14 // xx 00: duty % * 256 (0 - auto), online
#define PS_REG_FAN_STAT  0x87 // min duty, target duty (/ 256 %), rpm

#define PS_FAN_VALID_MS  2000

#define PS_RX_SIZE 32 // power of 2
#define PS_TX_SIZE 8  // power of 2

typedef struct {
  uint32_t id;
  uint8_t data[8];
} ps_frame_t;

ps_tel_t ps_tel;
ps_fan_t ps_fan;
float ps_set_v;
float ps_set_i;

static ps_frame_t ps_rx_buf[PS_RX_SIZE]; // filled in CAN interrupt
static volatile uint8_t ps_rx_head;
static uint8_t ps_rx_tail;
static volatile uint32_t ps_rx_total;

static ps_frame_t ps_tx_buf[PS_TX_SIZE];
static uint8_t ps_tx_head;
static uint8_t ps_tx_tail;
static can_tx_t ps_can_tx;

static uint32_t ps_link_us = 5000000;
static uint32_t ps_rx_time;
static uint8_t ps_rx_valid;
static uint16_t ps_seq;

static uint32_t ps_poll_time;

static uint32_t ps_sent_v;    // raw, last sent online set points
static uint32_t ps_sent_i;
static uint8_t ps_sent_valid;
static uint32_t ps_sent_time;

static ps_raw_t ps_raw_rx[PS_RAW_NUM];
static uint8_t ps_raw_cnt;
static uint8_t ps_raw_reg;
static uint8_t ps_raw_on;

static uint8_t ps_fan_req;
static uint8_t ps_fan_sent;
static uint8_t ps_fan_sent_valid;
static uint32_t ps_fan_sent_time;
static uint32_t ps_fan_rx_time;
static uint8_t ps_fan_rx_valid;

static uint8_t ps_ofl_state;
static uint8_t ps_ofl_ack;    // bit0 - voltage, bit1 - current
static uint32_t ps_ofl_time;

//---------------------------------------------------------------------------
static uint32_t ps_get_u32(const uint8_t* p)
{
  return ((uint32_t) p[0] << 24) | ((uint32_t) p[1] << 16) | ((uint32_t) p[2] << 8) | p[3];
}

static uint32_t ps_raw_v(float v)
{
  if (v < 0.0f) v = 0.0f;
  return (uint32_t) (v * 1024.0f + 0.5f);
}

static uint32_t ps_raw_i(float i)
{
  if (i < 0.0f) i = 0.0f;
  return (uint32_t) (i * (1024.0f / PS_I_NOM) + 0.5f);
}

static void ps_tx_add(uint32_t id, uint8_t reg, uint32_t value)
{
  ps_frame_t* f;
  uint8_t next;

  next = (ps_tx_head + 1) & (PS_TX_SIZE - 1);
  if (next == ps_tx_tail) return; // full: frame lost (set points are resent)

  f = &ps_tx_buf[ps_tx_head];
  f->id = id;
  f->data[0] = (id == PS_ID_SET) ? 0x01 : 0x00;
  f->data[1] = reg;
  f->data[2] = 0;
  f->data[3] = 0;
  f->data[4] = value >> 24;
  f->data[5] = value >> 16;
  f->data[6] = value >> 8;
  f->data[7] = value;

  ps_tx_head = next;
}

static void ps_tx_frame(uint32_t id, const uint8_t* data)
{
  uint8_t next;

  next = (ps_tx_head + 1) & (PS_TX_SIZE - 1);
  if (next == ps_tx_tail) return;

  ps_tx_buf[ps_tx_head].id = id;
  memcpy(ps_tx_buf[ps_tx_head].data, data, 8);
  ps_tx_head = next;
}

static void ps_tx_proc(void)
{
  ps_frame_t* f;

  while (ps_tx_tail != ps_tx_head)
  {
    f = &ps_tx_buf[ps_tx_tail];

    ps_can_tx.id = f->id;
    ps_can_tx.id_type = CAN_ID_EXT;
    ps_can_tx.tx_frame_type = 0;
    ps_can_tx.data_len = 8;
    ps_can_tx.error_state_indy = 0;
    ps_can_tx.bit_rate_switch = 0;
    ps_can_tx.fd_format = 0;
    ps_can_tx.tx_ev_cntrl = 0;
    ps_can_tx.msg_marker = 0;
    memcpy(ps_can_tx.buf, f->data, 8);

    if (can_add_tx_msg(&ps_can_tx)) return; // hardware fifo is full - next time

    ps_tx_tail = (ps_tx_tail + 1) & (PS_TX_SIZE - 1);
  }
}

static void ps_parse_tel(const uint8_t* d)
{
  uint32_t v;
  float f;

  v = ps_get_u32(&d[4]);
  f = (float) v / 1024.0f;

  switch (d[1]) {
    case 0x0E: ps_tel.hours = v; break;
    case 0x70: ps_tel.in_p = f; break;
    case 0x71: ps_tel.in_f = f; break;
    case 0x72: ps_tel.in_i = f; break;
    case 0x73: ps_tel.out_p = f; break;
    case 0x74: ps_tel.eff = f * 100.0f; break;
    case 0x75: ps_tel.out_v = f; break;
    case 0x76: ps_tel.i_lim = f * PS_I_NOM; break;
    case 0x78: ps_tel.in_v = f; break;
    case 0x7F: ps_tel.t_out = f; break;
    case 0x80: ps_tel.t_in = f; break;
    case 0x81: ps_tel.out_i = f; break;
    case 0x83: ps_tel.status = v; break;
  }
}

static void ps_rx_proc(void)
{
  ps_frame_t* f;

  while (ps_rx_tail != ps_rx_head)
  {
    f = &ps_rx_buf[ps_rx_tail];

    if ( (f->id | 1) == (PS_ID_TEL_RSP | 1) )
    {
      ps_parse_tel(f->data);
      ps_rx_time = tick_get_count();
      ps_rx_valid = 1;
      if (f->id == PS_ID_TEL_RSP) ps_seq++; // last frame of packet
    }

    if ( ps_raw_on && ((f->id | 1) != (PS_ID_TEL_RSP | 1)) && (f->data[1] == ps_raw_reg) && (ps_raw_cnt < PS_RAW_NUM) )
    {
      ps_raw_rx[ps_raw_cnt].id = f->id;
      memcpy(ps_raw_rx[ps_raw_cnt].data, f->data, 8);
      ps_raw_cnt++;
    }

    if ( (f->id == PS_ID_GET_RSP) && (f->data[1] == PS_REG_FAN_STAT) )
    {
      ps_fan.duty_min = ( (((uint32_t) f->data[2] << 8) | f->data[3]) + 128 ) >> 8;
      ps_fan.duty_tgt = ( (((uint32_t) f->data[4] << 8) | f->data[5]) + 128 ) >> 8;
      ps_fan.rpm = ((uint16_t) f->data[6] << 8) | f->data[7];
      ps_fan_rx_time = tick_get_count();
      ps_fan_rx_valid = 1;
    }

    if ( (f->id == PS_ID_SET_ACK) && (f->data[0] == 0x01) )
    {
      if (f->data[1] == PS_REG_V_OFFLINE) ps_ofl_ack |= 1;
      if (f->data[1] == PS_REG_I_OFFLINE) ps_ofl_ack |= 2;
    }

    ps_rx_tail = (ps_rx_tail + 1) & (PS_RX_SIZE - 1);
  }
}

// CAN interrupt: frames are taken from small hardware fifo at once (telemetry: 14 frames in 25 ms)
static void ps_can_on_rx(uint32_t fifo)
{
  can_rx_t rx;
  ps_frame_t* f;
  uint8_t next;

  while (can_get_rxfifo(fifo, &rx) == 0)
  {
    ps_rx_total++;

    if ( (rx.id_type != CAN_ID_EXT) || (rx.data_len != 8) ) continue;

    next = (ps_rx_head + 1) & (PS_RX_SIZE - 1);
    if (next == ps_rx_tail) continue; // overflow

    f = &ps_rx_buf[ps_rx_head];
    f->id = rx.id;
    memcpy(f->data, rx.buf, 8);
    ps_rx_head = next;
  }
}

static void ps_task(uint32_t tag)
{
  uint32_t now;
  uint32_t rv;
  uint32_t ri;
  uint8_t link;
  uint8_t d[8];

  now = tick_get_count();

  if (can_get_psr() & FDCAN_PSR_BO) can_restart(); // bus off -> restart

  ps_rx_proc();

  link = ps_link();

  if ( (now - ps_poll_time) >= (uint32_t) PS_POLL_MS * 1000 )
  {
    ps_poll_time = now;
    ps_tx_add(PS_ID_TEL_REQ, 0, 0);
    if (link)
    {
      memset(d, 0, 8);
      d[0] = 0x01;
      d[1] = PS_REG_FAN_STAT;
      ps_tx_frame(PS_ID_GET, d);
    }
  }

  if (link == 0) { ps_sent_valid = 0; ps_fan_sent_valid = 0; } // after reconnection set points are sent at once

  if (link)
  {
    if ( (ps_fan_sent_valid == 0) || (ps_fan_req != ps_fan_sent) ||
         (ps_fan_req && ((now - ps_fan_sent_time) >= (uint32_t) PS_RESEND_MS * 1000)) )
    {
      memset(d, 0, 8);
      d[0] = 0x01;
      d[1] = PS_REG_FAN_DUTY;
      d[2] = ps_fan_req; // duty * 256 (100 % = 0x6400)
      ps_tx_frame(PS_ID_SET, d);
      ps_fan_sent = ps_fan_req;
      ps_fan_sent_valid = 1;
      ps_fan_sent_time = now;
    }
  }

  if (link && (ps_set_v > 0.0f))
  {
    rv = ps_raw_v(ps_set_v);
    ri = ps_raw_i(ps_set_i);

    if ( (ps_sent_valid == 0) || (rv != ps_sent_v) || (ri != ps_sent_i) ||
         ((now - ps_sent_time) >= (uint32_t) PS_RESEND_MS * 1000) )
    {
      ps_tx_add(PS_ID_SET, PS_REG_V_ONLINE, rv);
      ps_tx_add(PS_ID_SET, PS_REG_I_ONLINE, ri);
      ps_sent_v = rv;
      ps_sent_i = ri;
      ps_sent_valid = 1;
      ps_sent_time = now;
    }
  }

  if (ps_ofl_state == PS_OFL_WAIT)
  {
    if (ps_ofl_ack == 3) ps_ofl_state = PS_OFL_OK;
    else if ( (now - ps_ofl_time) >= (uint32_t) PS_ACK_MS * 1000 ) ps_ofl_state = PS_OFL_FAIL;
  }

  ps_tx_proc();
}

//---------------------------------------------------------------------------
void ps_set_timeout(uint16_t ms)
{
  ps_link_us = (uint32_t) ms * 1000;
}

uint8_t ps_link(void)
{
  if (ps_rx_valid == 0) return 0;
  if ( (tick_get_count() - ps_rx_time) > ps_link_us ) { ps_rx_valid = 0; return 0; }
  return 1;
}

uint16_t ps_tel_seq(void)
{
  return ps_seq;
}

uint32_t ps_rx_cnt(void)
{
  return ps_rx_total;
}

void ps_set_online(float v, float i)
{
  ps_set_v = v;
  ps_set_i = i;
}

void ps_write_offline(float v, float i)
{
  ps_ofl_ack = 0;
  ps_ofl_time = tick_get_count();
  ps_ofl_state = PS_OFL_WAIT;
  ps_tx_add(PS_ID_SET, PS_REG_V_OFFLINE, ps_raw_v(v));
  ps_tx_add(PS_ID_SET, PS_REG_I_OFFLINE, ps_raw_i(i));
}

uint8_t ps_offline_state(void)
{
  return ps_ofl_state;
}

void ps_fan_set(uint8_t duty)
{
  if (duty > 100) duty = 100;
  ps_fan_req = duty;
  ps_fan.duty_set = duty;
}

uint8_t ps_fan_ok(void)
{
  if (ps_fan_rx_valid == 0) return 0;
  if ( (tick_get_count() - ps_fan_rx_time) > (uint32_t) PS_FAN_VALID_MS * 1000 ) { ps_fan_rx_valid = 0; return 0; }
  return 1;
}

void ps_raw_send(uint32_t id, const uint8_t* data)
{
  ps_raw_cnt = 0;
  ps_raw_reg = data[1];
  ps_raw_on = 1;
  ps_tx_frame(id, data);
}

uint8_t ps_raw_get(ps_raw_t* buf)
{
  memcpy(buf, ps_raw_rx, sizeof(ps_raw_rx));
  return ps_raw_cnt;
}

void ps_init(void)
{
  can_init(0, ps_can_on_rx);
  ps_poll_time = tick_get_count();
  st_add_task(ps_task, SYS_STF_RING);
}

//---------------------------------------------------------------------------
