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
//---------------------------------------------------------------------------
#if defined (STM32G431xx) || \
    defined (STM32G441xx)

  #define UART_DEV_NUM 4
#endif

#if defined (STM32G471xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx) || \
    defined (STM32GBK1CB) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)

  #define UART_DEV_NUM 5
#endif
//---------------------------------------------------------------------------
uart_t* uart_list[UART_DEV_NUM];

//---------------------------------------------------------------------------
void uart_rx_reset(uart_t* inst)
{
  inst->dma_rx->CNDTR = inst->rx_buf_size;
  inst->dma_rx->CMAR  = (uint32_t) inst->rx_buf;
  inst->dma_rx->CCR   = UART_RX_DMA_BLOCK_MASK;

  inst->rx_ready = 0;
  inst->rx_size = 0;
}

void uart_rx_stop(uart_t* inst)
{
  inst->rx_size = inst->rx_buf_size - inst->dma_rx->CNDTR;
  inst->dma_rx->CCR   = 0;
}

// return: 0:ok,  !=0 ->sys_error_code
uint8_t uart_init(uart_t* inst)
{
  IRQn_Type irq;
  
  inst->tag = (uint32_t) inst;

  //setup
  if (inst->dir_port) pin_clr(inst->dir_port, inst->dir_pin);

  if (inst->port == USART1)
  {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    inst->dma_tx = dma_get(DMA_ID_USART1_TX, 0);
    inst->dma_rx= dma_get(DMA_ID_USART1_RX, 0);

    if (inst->dma_tx == 0 || inst->dma_rx == 0)  return SYS_ERR_DMA_CROSS;

    irq = USART1_IRQn;

    uart_list[0] = inst;
  }

  if (inst->port == USART2)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;

    inst->dma_tx = dma_get(DMA_ID_USART2_TX, 0);
    inst->dma_rx = dma_get(DMA_ID_USART2_RX, 0);

    if (inst->dma_tx == 0 || inst->dma_rx == 0) return SYS_ERR_DMA_CROSS;

    irq = USART2_IRQn;

    uart_list[1] = inst;
  }

  if (inst->port == USART3)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART3EN;

    inst->dma_tx = dma_get(DMA_ID_USART3_TX, 0);
    inst->dma_rx = dma_get(DMA_ID_USART3_RX, 0);

    if (inst->dma_tx == 0 || inst->dma_rx == 0) return SYS_ERR_DMA_CROSS;

    irq = USART3_IRQn;

    uart_list[2] = inst;
  }

  if (inst->port == UART4)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_UART4EN;

    inst->dma_tx = dma_get(DMA_ID_USART4_TX, 0);
    inst->dma_rx = dma_get(DMA_ID_USART4_RX, 0);

    if (inst->dma_tx == 0 || inst->dma_rx == 0) return SYS_ERR_DMA_CROSS;

    irq = UART4_IRQn;

    uart_list[3] = inst;
  }

#ifdef RCC_APB1ENR1_UART5EN
  if (inst->port == UART5)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_UART5EN;

    inst->dma_tx = dma_get(DMA_ID_USART5_TX, 0);
    inst->dma_rx = dma_get(DMA_ID_USART5_RX, 0);

    if (inst->dma_tx == 0 || inst->dma_rx == 0) return SYS_ERR_DMA_CROSS;

    irq = UART5_IRQn;

    uart_list[4] = inst;
  }
#endif

  uart_set_baud_rate(inst, inst->baude_rate);

  inst->port->CR3 = USART_CR3_DMAT | USART_CR3_DMAR  | USART_CR3_ONEBIT;

  if (inst->bidir) inst->port->CR3 |= USART_CR3_HDSEL;

  inst->port->ISR;
  inst->port->RDR;
  inst->port->ICR = USART_ICR_TCCF | USART_ICR_IDLECF;

  inst->port->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_IDLEIE;

  inst->dma_tx->CPAR = (uint32_t) &inst->port->TDR;
  inst->dma_rx->CPAR = (uint32_t) &inst->port->RDR;

  uart_rx_reset(inst);

  NVIC_EnableIRQ(irq);

  inst->port->CR1 |= USART_CR1_UE;

  return 0;
}

void uart_set_baud_rate(uart_t* inst, uint32_t baud_rate)
{
  if (inst->port == USART1) inst->port->BRR = (F_APB2/baud_rate);
  else inst->port->BRR = (F_APB1/baud_rate);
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
  if (inst->bidir) inst->port->CR1 &= ~USART_CR1_RE;

  if (inst->dir_port) pin_set(inst->dir_port, inst->dir_pin);

  inst->tx_busy = 1;

  inst->dma_tx->CCR = 0;
  inst->dma_tx->CNDTR = tx_size;
  inst->dma_tx->CMAR  = (uint32_t) tx_buf;
  inst->dma_tx->CCR   = UART_TX_DMA_BLOCK_MASK;
  inst->port->CR1 |= USART_CR1_TCIE;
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

    if (inst->bidir) inst->port->CR1 |= USART_CR1_RE;

    inst->port->CR1 &= ~USART_CR1_TCIE;

    if (inst->dir_port) pin_clr(inst->dir_port, inst->dir_pin);

    inst->tx_busy = 0;

    if (inst->tx_handler) inst->tx_handler(inst->tag);
  }
}

//---------------------------------------------------------------------------
void USART1_IRQHandler(void)
{
  uart_irq_handler(uart_list[0]);
}

void USART2_IRQHandler(void)
{
  uart_irq_handler(uart_list[1]);
}

void USART3_IRQHandler(void)
{
  uart_irq_handler(uart_list[2]);
}

void UART4_IRQHandler(void)
{
  uart_irq_handler(uart_list[3]);
}

#ifdef RCC_APB1ENR1_UART5EN
void UART5_IRQHandler(void)
{
  uart_irq_handler(uart_list[4]);
}
#endif

//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus
//---------------------------------------------------------------------------

