//---------------------------------------------------------------------------
// settings of SYS (flash), see task_cld.txt section 8
//---------------------------------------------------------------------------
#ifndef _HK_APPCFG_H
#define _HK_APPCFG_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define CFG_VSEL_NORM 0
#define CFG_VSEL_FULL 1

#define CFG_REG_I 0
#define CFG_REG_P 1
#define CFG_REG_PSU 2 // power supply mode, task_cld.txt section 12

// crc must be the last 2 bytes (flash module), size multiple of 4 - no tail padding
typedef struct {
  // CHARGE
  float v_full;        // V
  float v_norm;        // V, online + offline
  float i_max;         // A
  float i_def;         // A
  float p_max;         // W
  float p_def;         // W
  float i_start;       // A, offline
  float ramp_step;     // A
  float i_ready;       // A
  float i_ready_hyst;  // A
  // BAT
  float bat_vlo;       // V
  float bat_vhi;       // V
  // GEN
  float gen_vlo;       // V
  float gen_vhi;       // V
  float gen_flo;       // Hz
  float gen_fhi;       // Hz
  // SYS
  float ps_tmax;       // C

  uint16_t ramp_period;  // s
  uint16_t ready_time;   // s
  uint16_t ps_timeout;   // s
  uint16_t fd_ps;        // s, fail delay of group PS
  uint16_t fd_bat;       // s, fail delay of group BAT
  uint16_t fd_gen;       // s, fail delay of group GEN

  uint8_t v_sel;         // CFG_VSEL_xxx
  uint8_t reg_mode;      // CFG_REG_xxx
  uint8_t sound;         // 0 - off, 1 - on
  uint8_t fan_ctrl;      // 0 - fan of PS by PS (auto), 1 - by SYS on Tout

  uint16_t fan_t1;       // C, Tout >= fan_t1 -> fan_dmin
  uint16_t fan_t2;       // C, Tout >= fan_t2 -> 100 %
  uint16_t fan_dmin;     // %
  uint16_t crc;
} cfg_t;

extern cfg_t cfg;

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_APPCFG_H
