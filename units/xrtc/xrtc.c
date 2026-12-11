//------------------------------------------------------------------------------------------
#include "system.h"
#include <string.h>
#include "pins.h"
#include "i2c.h"
#include "convs.h"
#include "xrtc_cfg.h"
#include "xrtc.h"
//------------------------------------------------------------------------------------------

i2c_t xrtc_bus;
uint8_t xrtc_buf[16];
xrtc_block_t xrtc_tx_buf;
xrtc_block_t xrtc_rx_buf;
uint8_t xrtc_state;
uint8_t xrtc_value;
uint8_t xrtc_set_req;

void xrtc_set_block(xrtc_block_t* block)
{
  xrtc_buf[0] = 0; //addr
  xrtc_buf[1] = bin2bcd(block->sec) | (1 - block->run) << 7 ; //sec
  xrtc_buf[2] = bin2bcd(block->min);  //min
  xrtc_buf[3] = bin2bcd(block->hour); //hour
  xrtc_buf[4] = bin2bcd(block->day);  //day
  xrtc_buf[5] = bin2bcd(block->date); //date
  xrtc_buf[6] = bin2bcd(block->month); //month
  xrtc_buf[7] = bin2bcd(block->year);  //year
  xrtc_buf[8] = block->cfg; //cfg
}

void xrtc_get_block(xrtc_block_t* block)
{
  block->run = 1 - ( (xrtc_buf[0] >> 7) & 1);
  block->sec = bcd2bin(xrtc_buf[0] & 0x7f);
  block->min = bcd2bin(xrtc_buf[1] & 0x7f);
  block->hour = bcd2bin(xrtc_buf[2] & 0x3f);
  block->day = bcd2bin(xrtc_buf[3] & 0x7);
  block->date = bcd2bin(xrtc_buf[4] & 0x3f);
  block->month = bcd2bin(xrtc_buf[5] & 0x1f);
  block->year = bcd2bin(xrtc_buf[6]);
  block->cfg = xrtc_buf[7];
}


void xrtc_set_value(uint8_t index, uint8_t value)
{
  xrtc_value = value;
  
  xrtc_set_req = index;
}

void xrtc_set_clock(xrtc_block_t* blk)
{
  memcpy(&xrtc_tx_buf, blk, sizeof(xrtc_block_t));
  
  xrtc_set_req = 0xff;
}

uint8_t xrtc_set_busy(void)
{
  return (xrtc_set_req != 0);
}


void xrtc_startup(void)
{
  xrtc_buf[0] = 0; //addr
  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 1); // set_pointer_sec

  i2c_read_block_wait(&xrtc_bus, xrtc_buf, 1);  //read sec_run

  xrtc_buf[1] = xrtc_buf[0] & 0x7f; //run_clock 
  xrtc_buf[0] = 0;
  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 2); //set_sec_run

  //
  xrtc_buf[0] = 7; //addr
  xrtc_buf[1] = 0x11; //cfg
  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 2); //set_cfg
}

void xrtc_main(uint32_t tag)
{
  if (xrtc_state == 0) return;

  switch (xrtc_state) {
    case 1: {
      xrtc_buf[0] = 0; //addr
      i2c_write_block(&xrtc_bus, xrtc_buf, 1);
      xrtc_state = 2;
      return;
    }

    case 2: {
      if (i2c_busy(&xrtc_bus)) return;

      i2c_read_block(&xrtc_bus, xrtc_buf, 8);
      xrtc_state = 3;
      return;
    }

    case 3: {
      if (i2c_busy(&xrtc_bus)) return;

      xrtc_get_block(&xrtc_rx_buf);

      if (xrtc_set_req == 0) {xrtc_state = 1; return;}

      xrtc_state = 4;
      return;
    }
    
    case 4: {
      if (xrtc_set_req != 0xff) memcpy(&xrtc_tx_buf, &xrtc_rx_buf, sizeof(xrtc_block_t));
      
      switch (xrtc_set_req) {
        case 1: {xrtc_tx_buf.run = xrtc_value; break;}
        case 2: {xrtc_tx_buf.sec = xrtc_value; break;}
        case 3: {xrtc_tx_buf.min = xrtc_value; break;}
        case 4: {xrtc_tx_buf.hour = xrtc_value; break;}
        case 5: {xrtc_tx_buf.day = xrtc_value; break;}
        case 6: {xrtc_tx_buf.date = xrtc_value; break;}
        case 7: {xrtc_tx_buf.month = xrtc_value; break;}
        case 8: {xrtc_tx_buf.year = xrtc_value; break;}
        case 9: {xrtc_tx_buf.cfg = xrtc_value; break;}
      }    
      
      xrtc_set_block(&xrtc_tx_buf);
      
      i2c_write_block(&xrtc_bus, xrtc_buf, 9);
      
      xrtc_state = 5;
      return;
    }
      
    case 5: {
      if (i2c_busy(&xrtc_bus)) return;
      
      xrtc_set_req = 0;
      xrtc_state = 1;
      break;
    }
  }
}


void xrtc_test(void)
{
  pin_set(GPIOB, 12);


  xrtc_buf[0] = 7; //addr
  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 1);
  i2c_read_block_wait(&xrtc_bus, xrtc_buf, 1);

  xrtc_buf[0] = 0; //addr
  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 1);
  i2c_read_block_wait(&xrtc_bus, xrtc_buf, 1);


//  xrtc_buf[1] = xrtc_buf[0] & 0x7f; //run_clock
//  xrtc_buf[0] = 0;
//  xrtc_buf[0] = 0;
//  xrtc_buf[1] = 0;
//  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 2);

  //
//  xrtc_buf[0] = 7; //addr
//  xrtc_buf[1] = 0x11; //cfg
//  i2c_write_block_wait(&xrtc_bus, xrtc_buf, 2);
  pin_clr(GPIOB, 12);

}


xrtc_block_t* xrtc_get_monitor(void)
{
  return &xrtc_rx_buf;
}

uint8_t xrtc_init(I2C_TypeDef* port)
{
  uint8_t init_result;

  tick_delay_us(100UL*1000UL);

  xrtc_bus.port = port;
  xrtc_bus.options = (I2C_CFG_INT_DRIVE*0) | (I2C_CFG_DMA_DRIVE*1);
  xrtc_bus.tx_handler = 0;
  xrtc_bus.addr = XRTC_ADDR;
  xrtc_bus.buf = xrtc_buf;

  xrtc_bus.scl_freq = XRTC_CLK;
  i2c_init(&xrtc_bus);

  tick_delay_us(100*1000);

  init_result = i2c_test_addr(&xrtc_bus, XRTC_ADDR); // = 0 ->ok
  if (init_result) return init_result;

  xrtc_startup();

  xrtc_state = 1;

  st_add_task(xrtc_main, SYS_STF_RING);
//  st_add_task(xrtc_main, SYS_STF_100Hz);
  return 0;
}


//------------------------------------------------------------------------------------------



