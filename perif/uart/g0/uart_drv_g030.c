//---------------------------------------------------------------------------
#include "system.h"
#include "dma.h"
#include "pins.h"
#include "uart.h"

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#define UART_TX_DMA_BLOCK_MASK (DMA_CCR_MINC |  DMA_CCR_PSIZE_1 | DMA_CCR_DIR  | DMA_CCR_EN)
#define UART_RX_DMA_BLOCK_MASK (DMA_CCR_MINC |  DMA_CCR_PSIZE_1 | 0            | DMA_CCR_EN)

#define UART_DEV_NUM 2

uart_t* uart_irq[UART_DEV_NUM];
//---------------------------------------------------------------------------
void uart_switch_to_rx(uart_t* inst)
{
  inst->dma_tx->CCR = 0;
  inst->dma_tx->CPAR = (uint32_t) &inst->port->RDR;
  inst->dma_tx->CMAR  = (uint32_t) inst->rx_buf;
  inst->dma_tx->CNDTR = inst->rx_buf_size;
  dma_set_mux(inst->dma_tx, inst->rx_dma_id);
  inst->dma_tx->CCR   = UART_RX_DMA_BLOCK_MASK;

  if (inst->bidir)
  {
    inst->port->CR1 &= ~(USART_CR1_TE | USART_CR1_TCIE);
    inst->port->CR1 |= USART_CR1_UE | USART_CR1_RE | USART_CR1_IDLEIE;
  }
}

void uart_switch_to_tx(uart_t* inst, uint8_t* tx_buf, uint16_t tx_size)
{
  inst->dma_tx->CCR = 0;
  inst->dma_tx->CPAR = (uint32_t) &inst->port->TDR;
  inst->dma_tx->CMAR  = (uint32_t) tx_buf;
  inst->dma_tx->CNDTR = tx_size;
  dma_set_mux(inst->dma_tx, inst->tx_dma_id);
  inst->dma_tx->CCR   = UART_TX_DMA_BLOCK_MASK;

  if (inst->bidir)
  {
    inst->port->CR1 &= ~(USART_CR1_RE | USART_CR1_IDLEIE);
    inst->port->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_TCIE;
  }
}

void uart_rx_reset(uart_t* inst)
{
  inst->rx_ready = 0;
  inst->rx_size = 0;

  uart_switch_to_rx(inst);
}

void uart_rx_stop(uart_t* inst)
{
  inst->rx_size = inst->rx_buf_size - inst->dma_tx->CNDTR;
}

// return: 0:ok,  !=0 ->sys_error_code
uint8_t uart_init(uart_t* inst)
{
  IRQn_Type irq;

  //setup
  if (inst->dir_port) pin_clr(inst->dir_port, inst->dir_pin);

  if (inst->port == USART1)
  {
    RCC->APBENR2 |= RCC_APBENR2_USART1EN;

    inst->tx_dma_id = DMA_ID_USART1_TX;
    inst->rx_dma_id = DMA_ID_USART1_RX;

    irq = USART1_IRQn;

    uart_irq[0] = inst;
  }

  if (inst->port == USART2)
  {
    RCC->APBENR1 |= RCC_APBENR1_USART2EN;

    inst->tx_dma_id = DMA_ID_USART2_TX;
    inst->rx_dma_id = DMA_ID_USART2_RX;

    irq = USART2_IRQn;

    uart_irq[1] = inst;
  }

  inst->dma_tx = dma_get(0, 0);
  if (inst->dma_tx == 0)  return SYS_ERR_DMA_CROSS;

  uart_set_baud_rate(inst, inst->baude_rate);

  inst->port->CR3 = USART_CR3_DMAT | USART_CR3_DMAR  | USART_CR3_ONEBIT;
  if (inst->stops) inst->port->CR2 = USART_CR2_STOP_0*2;

  if (inst->bidir) inst->port->CR3 |= USART_CR3_HDSEL;

  inst->port->ISR;
  inst->port->RDR;
  inst->port->ICR = USART_ICR_TCCF | USART_ICR_IDLECF;

//  inst->port->CR1 = USART_CR1_RE | USART_CR1_IDLEIE;

//  inst->dma_tx->CPAR = (uint32_t) &inst->port->TDR;
//  inst->dma_rx->CPAR = (uint32_t) &inst->port->RDR;

  uart_rx_stop(inst);

  uart_rx_reset(inst);

  NVIC_EnableIRQ(irq);

  if (inst->parity) inst->port->CR1 = USART_CR1_M0 | USART_CR1_PCE;
  // inst->parity == 1 -> even_parity [USART_CR1_PS = 0]
  if (inst->parity == 2) inst->port->CR1 |= USART_CR1_PS; // odd parity

  if (inst->bidir == 0)
  {
    inst->port->CR1 |= USART_CR1_UE  | USART_CR1_TE | USART_CR1_TCIE  | USART_CR1_RE | USART_CR1_IDLEIE;
  }
  uart_switch_to_rx(inst);

  return 0;
}

void uart_set_baud_rate(uart_t* inst, uint32_t baud_rate)
{
  inst->port->BRR = (F_APB/baud_rate);
}

uint8_t uart_tx_busy(uart_t* inst)
{
  return inst->tx_busy;
}

uint8_t uart_rx_ready (uart_t* inst)
{
  return inst->rx_ready;
}

uint16_t uart_rx_size(uart_t* inst)
{
  return inst->rx_size;
}

void uart_send_pack(uart_t* inst, uint8_t* tx_buf, uint16_t tx_size)
{
  if (inst->dir_port) pin_set(inst->dir_port, inst->dir_pin);

  inst->tx_busy = 1;

  uart_switch_to_tx(inst, tx_buf, tx_size);
}
//---------------------------------------------------------------------------
void uart_irq_handler(uart_t* inst)
{

  if (inst->port->ISR & USART_ISR_PE) inst->port->ICR = USART_ICR_PECF;

  if (inst->port->ISR & USART_ISR_FE) inst->port->ICR = USART_ICR_FECF;

  if (inst->port->ISR & USART_ISR_ORE) inst->port->ICR = USART_ICR_ORECF;

  if (inst->port->ISR & USART_ISR_IDLE)
  {
    inst->port->ICR = USART_ICR_IDLECF;

    uart_rx_stop(inst);

    if (inst->rx_size == 0) {uart_rx_reset(inst); return;}

    inst->rx_ready = 1;


    if (inst->rx_handler) inst->rx_handler(inst->tag);
  }

  if (inst->port->ISR & USART_ISR_TC)
  {
    inst->port->ICR = USART_ICR_TCCF;

    if (inst->dir_port) pin_clr(inst->dir_port, inst->dir_pin);

    uart_switch_to_rx(inst);

    inst->tx_busy = 0;

    if (inst->tx_handler) inst->tx_handler(inst->tag);
  }
}

//---------------------------------------------------------------------------
void USART1_IRQHandler(void)
{
  uart_irq_handler(uart_irq[0]);
}

void USART2_IRQHandler(void)
{
  uart_irq_handler(uart_irq[1]);
}

//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus
//---------------------------------------------------------------------------

