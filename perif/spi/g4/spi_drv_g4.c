//------------------------------------------------------------------
#include "system.h"
#include "pins.h"
#include "dma.h"
#include "spi.h"
//------------------------------------------------------------------
#define spiTxDmaBlockMask (DMA_CCR_MINC |  DMA_CCR_PSIZE_1*0 | DMA_CCR_DIR  | DMA_CCR_EN)
#define spiTxDmaDummyMask (           0 |  DMA_CCR_PSIZE_1*0 | DMA_CCR_DIR  | DMA_CCR_EN)
#define spiRxDmaBlockMask (DMA_CCR_MINC |  DMA_CCR_PSIZE_1*0 | DMA_CCR_TCIE | DMA_CCR_EN)
#define spiRxDmaDummyMask (           0 |  DMA_CCR_PSIZE_1*0 | DMA_CCR_TCIE | DMA_CCR_EN)
//------------------------------------------------------------------
// G4
#if defined (STM32G431xx) || \
    defined (STM32G441xx) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)
  #define SPI_DEV_NUM 3
#endif

#if defined (STM32G471xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx)

  #define SPI_DEV_NUM 4
#endif

#if defined (STM32GBK1CB)
#endif
//---------------------------------------------------------------------------
spi_t* spi_irq[SPI_DEV_NUM];
//------------------------------------------------------------------
void spi_dma_irq(spi_t* inst)
{
  inst->busy = 0;

  if (inst->cs_port) pin_set(inst->cs_port, inst->cs_pin);

  if (inst->tx_handler) inst->tx_handler((uint32_t) inst);
}
//------------------------------------------------------------------
void spi_dma_irq1(void)
{
  spi_dma_irq(spi_irq[0]);
}

void spi_dma_irq2(void)
{
  spi_dma_irq(spi_irq[1]);
}

void spi_dma_irq3(void)
{
  spi_dma_irq(spi_irq[2]);
}

#ifdef RCC_APB2ENR_SPI4EN
void spi_dma_irq4(void)
{
  spi_dma_irq(spi_irq[3]);
}
#endif

//------------------------------------------------------------------
uint8_t spi_init(spi_t* inst)
{
  uint8_t bit_first;
  uint8_t cpol;
  uint8_t cpha;

  inst->busy =  0;

  inst->dummy_write = 0xff;
  inst->dummy_read  = 0;

  if (inst->port == SPI1)
  {
    RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

    inst->dma_tx = dma_get(DMA_ID_SPI1_TX , 0);
    inst->dma_rx = dma_get(DMA_ID_SPI1_RX , spi_dma_irq1);

    spi_irq[0] = inst;
  }

  if (inst->port == SPI2)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_SPI2EN;

    inst->dma_tx = dma_get(DMA_ID_SPI2_TX , 0);
    inst->dma_rx = dma_get(DMA_ID_SPI2_RX , spi_dma_irq2);

    spi_irq[1] = inst;
  }

  if (inst->port == SPI3)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_SPI3EN;

    inst->dma_tx = dma_get(DMA_ID_SPI3_TX , 0);
    inst->dma_rx = dma_get(DMA_ID_SPI3_RX , spi_dma_irq3);

    spi_irq[2] = inst;
  }

#ifdef RCC_APB2ENR_SPI4EN
  if (inst->port == SPI4)
  {
    RCC->APB2ENR |= RCC_APB2ENR_SPI4EN;

    inst->dma_tx = dma_get(DMA_ID_SPI4_TX , 0);
    inst->dma_rx = dma_get(DMA_ID_SPI4_RX , spi_dma_irq4);

    spi_irq[3] = inst;
  }
#endif


  if (inst->dma_tx == 0 || inst->dma_rx == 0) return SYS_ERR_DMA_CROSS;

  inst->port->CR2 = SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN | SPI_CR2_FRXTH | (7*SPI_CR2_DS_0);
//  spi[spiCounter].port->CR2 =  SPI_CR2_FRXTH | (7*SPI_CR2_DS_0);

  bit_first = inst->options & 1;

  switch (inst->mode) {
    case SPI_MODE_0: {cpol = 0; cpha = 0; break;}
    case SPI_MODE_1: {cpol = 0; cpha = 1; break;}
    case SPI_MODE_2: {cpol = 1; cpha = 0; break;}
    case SPI_MODE_3: {cpol = 1; cpha = 1; break;}
    default: {cpol = 0; cpha = 0; inst->mode = 0; break;}
  }

  if (inst->baude_rate > 7) inst->baude_rate = 7;

  inst->port->CR1 = (cpol*SPI_CR1_CPOL) | (cpha*SPI_CR1_CPHA) | SPI_CR1_MSTR | (inst->baude_rate*SPI_CR1_BR_0) |
                    (bit_first*SPI_CR1_LSBFIRST) | SPI_CR1_SSI | SPI_CR1_SSM;

  inst->dma_tx->CPAR = (uint32_t) &inst->port->DR;
  inst->dma_rx->CPAR = (uint32_t) &inst->port->DR;

  inst->port->CR1 |= SPI_CR1_SPE;

//  spi[spiCounter].port->DR = 0xffffffff; //(uint16_t) 0xffff;
//  while ( spi[spiCounter].port->SR & SPI_SR_BSY) {};
  return 0;
}
//------------------------------------------------------------------
void spi_send_buf(spi_t* inst, uint8_t* tx_buf, uint8_t* rx_buf, uint16_t size)
{
  if (size == 0) return;

  inst->busy = 1;
  //-----------------------------------------------------------
  if (inst->cs_port) pin_clr(inst->cs_port, inst->cs_pin);
  //-----------------------------------------------------------
  // reset RX
  inst->dma_rx->CCR   = 0;
  inst->dma_rx->CNDTR = size;

  if (rx_buf)
  {
    inst->dma_rx->CMAR  = (uint32_t) rx_buf;
    inst->dma_rx->CCR   = spiRxDmaBlockMask;
  } else
  {
    inst->dma_rx->CMAR  = (uint32_t) &inst->dummy_read;
    inst->dma_rx->CCR   = spiRxDmaDummyMask;
  }
  //-----------------------------------------------------------
  // reset TX
  inst->dma_tx->CCR   = 0;
  inst->dma_tx->CNDTR = size;

  if (tx_buf)
  {
    inst->dma_tx->CMAR = (uint32_t) tx_buf;
    inst->dma_tx->CCR  = spiTxDmaBlockMask;
  } else
  {
    inst->dma_tx->CMAR = (uint32_t) &inst->dummy_write;
    inst->dma_tx->CCR  = spiTxDmaDummyMask;
  }
}
//------------------------------------------------------------------
uint8_t spi_send_byte(spi_t* inst, uint8_t value)
{
  inst->busy = 1;

  while (inst->port->SR & SPI_SR_BSY) {};

  while (inst->port->SR & SPI_SR_RXNE) {(uint8_t) inst->port->DR;}

  *(__IO uint8_t *) &inst->port->DR = value;

  while ( (inst->port->SR & SPI_SR_RXNE) != SPI_SR_RXNE ) {};

  inst->busy = 0;

  return (uint8_t) inst->port->DR;
}
//------------------------------------------------------------------
uint8_t spi_busy(spi_t* inst)
{
  return inst->busy;
}
//------------------------------------------------------------------
