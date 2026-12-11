//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_SPI_H
#define _HK_SPI_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
// spi MODEs
// 0: CPOL=0, CPHA=0 | Leading: Rising sample  | Trailing: Falling setup
// 1: CPOL=0, CPHA=1 | Leading: Rising setup   | Trailing: Falling sample
// 2: CPOL=1, CPHA=0 | Leading: Falling sample | Trailing: Rising setup
// 3: CPOL=1, CPHA=1 | Leading: Falling setup  | Trailing: Rising sample

#define SPI_MODE_0 (0)
#define SPI_MODE_1 (1)
#define SPI_MODE_2 (2)
#define SPI_MODE_3 (3)

// baud rate: PCLK/br
#define SPI_BR_2   0
#define SPI_BR_4   1
#define SPI_BR_8   2
#define SPI_BR_16  3
#define SPI_BR_32  4
#define SPI_BR_64  5
#define SPI_BR_128 6
#define SPI_BR_256 7

// bif first (default MSB_FIRST

#define SPI_MSB_FIRST 0
#define SPI_LSB_FIRST 1
//----------------------------------------------------------------------

typedef struct {
  // cfg
  uint32_t tag;

  SPI_TypeDef*   port;

  fpptr tx_handler;

  DMA_Channel_TypeDef* dma_tx;
  DMA_Channel_TypeDef* dma_rx;

  uint32_t       options;

  GPIO_TypeDef*  cs_port;
  uint8_t        cs_pin;

  uint8_t        baude_rate;
  uint8_t        mode;

  uint8_t   busy;

  uint8_t dummy_write;
  uint8_t dummy_read;
} spi_t;

//---------------------------------------------------------------------------
uint8_t spi_init(spi_t* inst);
uint8_t spi_send_byte(spi_t* inst, uint8_t value);
void spi_send_buf(spi_t* inst, uint8_t* tx_buf, uint8_t* rx_buf, uint16_t size);
uint8_t spi_busy(spi_t* inst);
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_SPI_H







//------------------------------------------------------------------
