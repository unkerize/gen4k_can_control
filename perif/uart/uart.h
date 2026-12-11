//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_UART_H
#define _HK_UART_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------

typedef struct {
  uint32_t tag;

  USART_TypeDef* port;
  uint32_t baude_rate;

  uint8_t*  rx_buf;
  uint16_t  rx_buf_size;
  uint16_t  rx_size;

  GPIO_TypeDef*  dir_port;
  uint8_t        dir_pin;

  fpptr tx_handler;
  fpptr rx_handler;

  DMA_Channel_TypeDef* dma_tx;
  DMA_Channel_TypeDef* dma_rx;

  uint8_t   tx_dma_id;
  uint8_t   rx_dma_id;

  uint8_t bidir;
  uint8_t parity; //0-no, 1-even, 2-odd
  uint8_t stops ; //0-1, 1-2

  uint8_t   tx_busy;
  uint8_t   rx_ready;
} uart_t;
//---------------------------------------------------------------------------
uint8_t uart_init(uart_t* inst);
void uart_set_baud_rate(uart_t* inst, uint32_t baud_rate);
uint8_t uart_tx_busy(uart_t* inst);
uint8_t uart_rx_ready(uart_t* inst);
void uart_send_pack(uart_t* inst, uint8_t* tx_buf, uint16_t tx_size);
void uart_rx_reset(uart_t* inst);
uint16_t uart_rx_size(uart_t* inst);

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_UART_H





