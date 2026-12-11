//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_INV_H
#define _HK_INV_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
#include "can_drv.h"
//---------------------------------------------------------------------------
#define INV_RUNMODE_INIT 0
#define INV_RUNMODE_STOP 1
#define INV_RUNMODE_GRID_CHRG    2
#define INV_RUNMODE_GRID_DISCHRG 3
#define INV_RUNMODE_INV   4
#define INV_RUNMODE_FAULT 5
   
// set_inv_parameters
#define INV_CMD_SET_CONTROL 1
#define INV_CMD_SET_MODE    2
#define INV_CMD_SET_SWITCH  3
#define INV_CMD_SET_FREQ    4
#define INV_CMD_SET_AC_NORM 5
#define INV_CMD_SET_CHRG    6
#define INV_CMD_SET_DISCHRG   7
#define INV_CMD_SET_AC_PROTEC 8
#define INV_CMD_SET_AC_ALARM  9
#define INV_CMD_SET_DC_PROTEC 10
#define INV_CMD_SET_DC_ALARM  11

#define INV_ALARM_BAT_UV 1
#define INV_ALARM_BAT_OV 2
#define INV_ALARM_GRID_UV 4
#define INV_ALARM_GRID_OV 8



typedef struct {
  uint8_t run_mode;

  float grid_voltage;
  float inv_voltage;
  float inv_current;

  float bat_voltage;
  float charge_current;
  float load_current;

  uint8_t temp1;
  uint8_t temp2;

  uint16_t power;

  uint8_t warn_flags;
  uint8_t off_grid_freq;

  uint8_t fault1;
  uint8_t fault2;
  uint8_t fault3;
  //--------------
} inv_monitor_t;


typedef struct {
  float ac_overvoltage_protection;  //220..258 [258]
  float ac_undervoltage_protection; //182..220 [182]

  float ac_overvoltage_alarm;  //220..258 [253]
  float ac_undervoltage_alarm; //182..220 [187]

  float bat_charge_voltage;  //20..30 [24]
  float bat_charge_current;  //5..100 [5]
  float bat_load_current;    //5..100 [5]

  float bat_overvoltage_protection;  //20..30.5 [30.5]
  float bat_undervoltage_protection; //19.5..30 [19.5]

  float bat_overvoltage_alarm;  //20..30 [30]
  float bat_undervoltage_alarm; //20..30 [20]
} inv_cfg_t;


typedef struct{
  uint16_t indx;
  uint16_t state;
  float value[2];
} inv_param_t;



void inv_set_dev_addr(uint8_t dev_addr);
void inv_set_can_tx(can_tx_t* tx);
void inv_set_control(uint8_t state); //0:Off, 1:On, 2:Reset
void inv_set_mode(uint8_t mode); //0:Grid-Charge, 1:Grid-Discharge
void inv_set_switch(uint8_t sw); //reserved
void inv_set_freq(uint8_t freq); //0:50Hz, 1:60Hz
void inv_set_ac_norm(uint8_t norm); //0:220V, 1:110V, 2:230V
void inv_set_chrg(float v, float i); //20..30V, 5..100A
void inv_set_dischrg(float i); //5..100A
void inv_set_ac_protec(float ov, float uv); //220..258V, 182..220V
void inv_set_ac_alarm(float ov, float uv);  //220..258V, 182..220V
void inv_set_dc_protec(float ov, float uv); //20..30.5V, 19.5..30V
void inv_set_dc_alarm(float ov, float uv); //20..30V, 20..30V

void inv_set_param(inv_param_t* param);
void inv_monitor_update(can_rx_t* cn_rx, inv_monitor_t* inv_mn);
void inv_init(uint8_t dev_addr, can_tx_t* cn_tx);

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_INV_H





