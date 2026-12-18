//---------------------------------------------------------------------------
// charge algorithm, modes and fails (task_cld.txt sections 4, 5, 6)
//---------------------------------------------------------------------------
#ifndef _HK_CHG_H
#define _HK_CHG_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define CHG_MODE_WAIT 0 // link with PS, wait for generator
#define CHG_MODE_WORK 1 // charge (generator is on)
#define CHG_MODE_FAIL 2 // fail latched, reset by operator
#define CHG_MODE_MENU 3 // menu: PS current 0, no charge, no fails control
#define CHG_MODE_PSU  4 // RegMode PSU: Vnorm / Imax, no charge (task_cld.txt section 12)

// fails, order = priority of display
#define CHG_F_PS_ALARM 0x01
#define CHG_F_BAT_VHI  0x02
#define CHG_F_BAT_VLO  0x04
#define CHG_F_GEN_VLO  0x08
#define CHG_F_GEN_VHI  0x10
#define CHG_F_GEN_FLO  0x20
#define CHG_F_GEN_FHI  0x40
#define CHG_F_NO_LINK  0x80 // displayed first
#define CHG_F_NUM      8

#define FAIL_BLOCK_MS 4000      // no fails after reset (time to enter menu)

#define CHG_READY_DV  0.2f      // ready: Vbat >= Vset - CHG_READY_DV

#define GEN_ON_V      100.0f    // generator is on: input voltage of PS >= GEN_ON_V
#define GEN_DET_MS    3000      // generator on / off is confirmed for this time

// status bits of PS (0x83) treated as alarm; bits of R4875 alarms are not known yet:
// 0x200 - output off by command (not alarm), 0x10000000 - seen in CC mode (not alarm)
#define PS_STATUS_ALARM_MASK 0x00000000UL

void chg_init(void);

uint8_t chg_mode(void);             // CHG_MODE_xxx
uint8_t chg_gen(void);              // 1 - generator is on (confirmed)
uint8_t chg_fails(void);            // CHG_F_xxx latched
uint8_t chg_fail_count(void);
const char* chg_fail_text(void);    // fail of top priority
void chg_fail_reset(void);          // operator (ESC)
void chg_set_menu(uint8_t on);      // 1 - menu (fails are cleared), 0 - back to work

uint8_t chg_ready(void);            // 1 - charge done
uint8_t chg_ready_event(void);      // 1 once on setting of ready

float chg_get_iset(void);           // operative set points
float chg_get_pset(void);
void chg_set_iset(float i);
void chg_set_pset(float p);

float chg_get_ips(void);            // current set point of PS now
float chg_get_vset(void);           // voltage set point (by Vsel)

uint8_t chg_get_out(void);          // PSU: 1 - output on
void chg_toggle_out(void);          // PSU: output on / off (key ENT), off after power on and fail

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_CHG_H
