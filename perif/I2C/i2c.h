//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_I2C_H
#define _HK_I2C_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
#include "i2c_drv.h"
//---------------------------------------------------------------------------
#define I2C_FSCL_10KHZ   0 // Standart mode
#define I2C_FSCL_100KHZ  1 // Standart mode
#define I2C_FSCL_400KHZ  2 // Fast mode
#define I2C_FSCL_1000KHZ 3 // Fast mode plus

#define I2C_CFG_INT_DRIVE (0<<0)
#define I2C_CFG_DMA_DRIVE (1<<0)

#define I2C_ERROR_NON         0
#define I2C_ERROR_BUS_ERROR   1
#define I2C_ERROR_ARBIT_LOST  2
#define I2C_ERROR_OVERRUN     3
#define I2C_ERROR_NOTACK      4
#define I2C_ERROR_TIMEOUT     5

//---------------------------------------------------------------------------
typedef struct {
  uint32_t tag;

  I2C_TypeDef*   port;
  uint32_t       options;

  fpptr tx_handler;

  DMA_Channel_TypeDef* dma_tx;
  DMA_Channel_TypeDef* dma_rx;

  uint32_t start_timeout;
  uint32_t timeout;

  uint8_t* buf;

  uint8_t addr;
  uint8_t scl_freq;

  uint8_t error;
  uint8_t busy;
  uint16_t buf_cnt;
  uint16_t size;

  // optional: pins for bus recovery (i2c_bus_recover), 0 - not used
  GPIO_TypeDef* scl_port;
  GPIO_TypeDef* sda_port;
  uint8_t scl_pin;
  uint8_t sda_pin;
} i2c_t;

void i2c_init(i2c_t* inst);
void i2c_write_block(i2c_t* inst, uint8_t* buf, uint16_t size);
void i2c_read_block(i2c_t* inst, uint8_t* buf, uint16_t size);
void i2c_set_addr(i2c_t* inst, uint8_t adr);
uint8_t i2c_test_addr(i2c_t* inst, uint8_t adr); // return 0:ok, 1=err
uint8_t i2c_busy(i2c_t* inst);
void i2c_reset(i2c_t* inst);
uint8_t i2c_bus_recover(i2c_t* inst); // free stuck bus (SDA held low): 9 SCL pulses + STOP; return 0 - bus free
uint32_t i2c_calc_timeout(uint8_t f_scl, uint16_t sym_num);

void i2c_set_clk(i2c_t* inst, uint8_t f_scl);
uint8_t i2c_wait(i2c_t* inst, uint16_t sym);

uint8_t i2c_write_byte_wait(i2c_t* inst, uint8_t value);
uint8_t i2c_read_byte_wait(i2c_t* inst, uint8_t* value);

uint8_t i2c_write_block_wait(i2c_t* inst, uint8_t* buf, uint16_t size);
uint8_t i2c_read_block_wait(i2c_t* inst, uint8_t* buf, uint16_t size);

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_UART_H


