//---------------------------------------------------------------------------
// Huawei R4875G1 power supply (PS) over CAN 125k, extended id
//---------------------------------------------------------------------------
#ifndef _HK_PS_H
#define _HK_PS_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define PS_I_NOM 75.0f             // nominal current, A (current raw = I / I_NOM * 1024)

#define PS_POLL_MS    500          // telemetry request period
#define PS_RESEND_MS  5000         // online set points resend period
#define PS_ACK_MS     1000         // wait of echo after offline write

#define PS_RAW_NUM 4               // service: answers captured after ps_raw_send

typedef struct {
  uint32_t id;
  uint8_t data[8];
} ps_raw_t;

// offline write state
#define PS_OFL_IDLE 0
#define PS_OFL_WAIT 1
#define PS_OFL_OK   2
#define PS_OFL_FAIL 3

typedef struct {
  float in_v;    // AC voltage, V
  float in_f;    // AC frequency, Hz
  float in_i;    // AC current, A
  float in_p;    // AC power, W
  float out_v;   // DC voltage, V
  float out_i;   // DC current, A
  float out_p;   // DC power, W
  float i_lim;   // current limit now, A
  float t_in;    // temperature of input, C
  float t_out;   // temperature of output, C
  float eff;     // efficiency, %
  uint32_t status; // status flags (0x83): 0x200 - output off by command
  uint32_t hours;  // operating hours
} ps_tel_t;

typedef struct {
  uint16_t rpm;      // fan speed (0x87)
  uint16_t duty_min; // %, minimal duty of PS now
  uint16_t duty_tgt; // %, duty target of PS now (max of own and set by CAN)
  uint16_t duty_set; // %, duty requested by SYS (0x14), 0 - auto
} ps_fan_t;

extern ps_tel_t ps_tel;   // last telemetry (valid while ps_link())
extern ps_fan_t ps_fan;   // fan status (valid while ps_fan_ok())
extern float ps_set_v;    // online set points (last requested), for INFO
extern float ps_set_i;

void ps_init(void);
void ps_set_timeout(uint16_t ms);        // no telemetry longer -> no link
uint8_t ps_link(void);                   // 1 - telemetry is received
uint16_t ps_tel_seq(void);               // +1 on each complete telemetry packet
uint32_t ps_rx_cnt(void);                // received frames (LED)

void ps_set_online(float v, float i);    // sent on change and every PS_RESEND_MS while link
void ps_write_offline(float v, float i); // EEPROM of PS, do not call often
uint8_t ps_offline_state(void);          // PS_OFL_xxx

// fan: duty 0 - auto of PS (sent once), 15..100 % - sent on change and every PS_RESEND_MS (online register)
void ps_fan_set(uint8_t duty);
uint8_t ps_fan_ok(void);                 // 1 - fan status received recently

// service (SysMon): any frame to PS, answers = frames (not telemetry) with same data[1] (register)
void ps_raw_send(uint32_t id, const uint8_t* data);
uint8_t ps_raw_get(ps_raw_t* buf);       // number of captured answers (0..PS_RAW_NUM)

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_PS_H
