//---------------------------------------------------------------------------
#include "system.h"
#include "can_drv.h"
#include "inv.h"
//---------------------------------------------------------------------------
// Inverter

uint8_t inv_dev_addr;
can_tx_t* inv_tx;

void inv_set_dev_addr(uint8_t dev_addr)
{
  inv_dev_addr = dev_addr;
}

void inv_set_can_tx(can_tx_t* tx)
{
  inv_tx = tx;
}

void inv_fill_can_header(void)
{
  inv_tx->id_type = 1;
  inv_tx->tx_frame_type = 0;
  inv_tx->data_len = 8; 
  inv_tx->error_state_indy = 0;
  inv_tx->bit_rate_switch = 0;
  inv_tx->fd_format = 0;
  inv_tx->tx_ev_cntrl = 0;
  inv_tx->msg_marker = 0;
  
  inv_tx->buf[0] = inv_dev_addr;
  inv_tx->buf[1] = 0;
  
  inv_tx->buf[6] = 0;
  inv_tx->buf[7] = 0;
}


void inv_cmd_exec(uint32_t id, uint16_t param1, uint16_t param2)
{
  inv_tx->id = id;
  
  inv_tx->buf[0] = inv_dev_addr;
  
  inv_tx->buf[2] = param1 & 0xff;
  inv_tx->buf[3] = param1 >> 8;
  
  inv_tx->buf[4] = param2 & 0xff;
  inv_tx->buf[5] = param2 >> 8;
  
  can_add_tx_msg(inv_tx);
}


void inv_set_control(uint8_t state) //0:Off, 1:On, 2:Reset
{
  inv_cmd_exec(0x02000A01, state, 0);
}


void inv_set_mode(uint8_t mode) //0:Grid-Charge, 1:Grid-Discharge
{
  inv_cmd_exec(0x02000A02, mode, 0);
}

void inv_set_switch(uint8_t sw) //reserved
{
  inv_cmd_exec(0x02000A06, sw, 0);
}

void inv_set_freq(uint8_t freq) //0:50Hz, 1:60Hz
{
  inv_cmd_exec(0x02000A11, freq, 0);
}

void inv_set_ac_norm(uint8_t norm) //0:220V, 1:110V, 2:230V
{
  uint8_t nrm;
  
  nrm = norm;
  
  if (nrm == 1) nrm = 0; //avoid 110V !!!
  
  inv_cmd_exec(0x02000A12, nrm, 0);
}

void inv_set_chrg(float v, float i) //20..30V, 5..100A
{
  uint16_t tempi[2];
  float tempf[2];
  
  tempf[0] = v * 10;
  tempf[1] = i * 10;
  
  tempi[0] = tempf[0];
  tempi[1] = tempf[1];
  
  inv_cmd_exec(0x02000A31, tempi[0], tempi[1]);
}

void inv_set_dischrg(float i) //5..100A
{
  uint16_t tempi;
  float tempf;
  
  tempf = i * 10;
  tempi = tempf;
  
  inv_cmd_exec(0x02000A32, 0, tempi);
}

void inv_set_ac_protec(float ov, float uv) //220..258V, 182..220V
{
  uint16_t tempi[2];
  float tempf[2];
  
  tempf[0] = ov * 10;
  tempf[1] = uv * 10;
  
  tempi[0] = tempf[0];
  tempi[1] = tempf[1];
  
  inv_cmd_exec(0x02000A13, tempi[0], tempi[1]);
}

void inv_set_ac_alarm(float ov, float uv)  //220..258V, 182..220V
{
  uint16_t tempi[2];
  float tempf[2];
  
  tempf[0] = ov * 10;
  tempf[1] = uv * 10;
  
  tempi[0] = tempf[0];
  tempi[1] = tempf[1];
  
  inv_cmd_exec(0x02000A14, tempi[0], tempi[1]);
}

void inv_set_dc_protec(float ov, float uv) //20..30.5V, 19.5..30V
{
  uint16_t tempi[2];
  float tempf[2];
  
  tempf[0] = ov * 10;
  tempf[1] = uv * 10;
  
  tempi[0] = tempf[0];
  tempi[1] = tempf[1];
  
  inv_cmd_exec(0x02000A33, tempi[0], tempi[1]);
}

void inv_set_dc_alarm(float ov, float uv) //20..30V, 20..30V
{
  uint16_t tempi[2];
  float tempf[2];
  
  tempf[0] = ov * 10;
  tempf[1] = uv * 10;
  
  tempi[0] = tempf[0];
  tempi[1] = tempf[1];
  
  inv_cmd_exec(0x02000A34, tempi[0], tempi[1]);
}

void inv_monitor_update(can_rx_t* cn_rx, inv_monitor_t* inv_mn)
{
  float temp;
  
  if (cn_rx->id == 0x010A0051)
  {
    inv_mn->run_mode = cn_rx->buf[1];
    
    temp = (cn_rx->buf[2] | (cn_rx->buf[3] << 8) );
    inv_mn->grid_voltage = temp/10;
    
    temp = (cn_rx->buf[4] | (cn_rx->buf[5] << 8) );
    inv_mn->inv_voltage =  temp/10;
    
    temp = (cn_rx->buf[6] | (cn_rx->buf[7] << 8) );
    inv_mn->inv_current =  temp/10;
  }
  
  if (cn_rx->id == 0x010A0052)
  {
    temp = (cn_rx->buf[2] | (cn_rx->buf[3] << 8) );
    inv_mn->bat_voltage = temp/10;
    
    temp = (cn_rx->buf[4] | (cn_rx->buf[5] << 8) );
    inv_mn->charge_current = temp/10;
    
    temp = (cn_rx->buf[6] | (cn_rx->buf[7] << 8) );
    inv_mn->load_current = temp/10;
  }
  
  if (cn_rx->id == 0x010A0053)
  {
    inv_mn->temp1 = cn_rx->buf[2];
    inv_mn->temp2 = cn_rx->buf[3];
    
    inv_mn->power = cn_rx->buf[4] | (cn_rx->buf[5] << 8);
    
    inv_mn->warn_flags = cn_rx->buf[6];
  }
  
  if (cn_rx->id == 0x010A0054)
  {
    inv_mn->off_grid_freq = cn_rx->buf[2];
    
    inv_mn->fault1 = cn_rx->buf[4]; 
    inv_mn->fault2 = cn_rx->buf[5]; 
    inv_mn->fault3 = cn_rx->buf[6]; 
  }
}

void inv_set_param(inv_param_t* param)
{
  switch (param->indx) {
    case INV_CMD_SET_CONTROL: {
      inv_set_control(param->state);
      break;
    }
    
    case INV_CMD_SET_MODE: {
      inv_set_mode(param->state);
      break;
    }
    
    case INV_CMD_SET_SWITCH: {
      inv_set_switch(param->state);
      break;
    }
    
    case INV_CMD_SET_FREQ: {
      inv_set_freq(param->state);
      break;
    }
    
    case INV_CMD_SET_AC_NORM: {
      inv_set_ac_norm(param->state);
      break;
    }
    
    case INV_CMD_SET_CHRG: {
      inv_set_chrg(param->value[0], param->value[1]);
      break;
    }
    
    case INV_CMD_SET_DISCHRG: {
      inv_set_dischrg(param->value[0]);
      break;
    }
    
    case INV_CMD_SET_AC_PROTEC: {
      inv_set_ac_protec(param->value[0], param->value[1]);
      break;
    }
    
    case INV_CMD_SET_AC_ALARM: {
      inv_set_ac_alarm(param->value[0], param->value[1]);
      break;
    }
    
    case INV_CMD_SET_DC_PROTEC: {
      inv_set_dc_protec(param->value[0], param->value[1]);
      break;
    }
    
    case INV_CMD_SET_DC_ALARM: {
      inv_set_dc_alarm(param->value[0], param->value[1]);
      break;
    }
  }
}


void inv_init(uint8_t dev_addr, can_tx_t* cn_tx)

{
  inv_dev_addr = dev_addr;
  
  inv_tx = cn_tx;

  inv_fill_can_header();
}

//---------------------------------------------------------------------------
