//---------------------------------------------------------------------------
// I2C
#include "system.h"
#include "i2c.h"
#include "dma.h"
#include "pins.h"
//---------------------------------------------------------------------------
#if defined (STM32G431xx) || \
    defined (STM32G441xx) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)
  #define I2C_DEV_NUM 3
#endif

#if defined (STM32G471xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx)
  #define I2C_DEV_NUM 4
#endif

#if defined (STM32GBK1CB)
#endif

i2c_t* i2c_irq[I2C_DEV_NUM];

void i2c_set_clk(i2c_t* inst, uint8_t f_scl)
{
  int32_t presc;
  int32_t scll;
  int32_t sclh;
  int32_t tsdadel;
  int32_t tscldel;

  inst->scl_freq = f_scl;

  switch (f_scl)  {
    case I2C_FSCL_10KHZ: {
      presc  = I2C_PRE_SM;
      scll = I2C_TSCLL_10K/I2C_TCLK_SM-1;
      sclh = I2C_TSCLH_10K/I2C_TCLK_SM-1;
      tsdadel = I2C_TSDADEL_SM/I2C_TCLK_SM;
      tscldel = I2C_TSCLDEL_SM/I2C_TCLK_SM-1;
      break;
    }

    case  I2C_FSCL_100KHZ: {
      presc = I2C_PRE_SM;
      scll = I2C_TSCLL_100K/I2C_TCLK_SM-1;
      sclh = I2C_TSCLH_100K/I2C_TCLK_SM-1;
      tsdadel = I2C_TSDADEL_SM/I2C_TCLK_SM;
      tscldel = I2C_TSCLDEL_SM/I2C_TCLK_SM-1;
      break;
    }

    case I2C_FSCL_400KHZ: {
      presc = I2C_PRE_FM;
      scll = I2C_TSCLL_400K/I2C_TCLK_FM-1;
      sclh = I2C_TSCLH_400K/I2C_TCLK_FM-1;
      tsdadel = I2C_TSDADEL_FM/I2C_TCLK_FM;
      tscldel = I2C_TSCLDEL_FM/I2C_TCLK_FM-1;

      break;
    }

    case I2C_FSCL_1000KHZ: {
      presc = I2C_PRE_FM;
      scll = I2C_TSCLL_1000K/I2C_TCLK_FM-1;
      sclh = I2C_TSCLH_1000K/I2C_TCLK_FM-1;
      tsdadel = I2C_TSDADEL_FMP/I2C_TCLK_FM;
      tscldel = I2C_TSCLDEL_FMP/I2C_TCLK_FM-1;
      break;
    }

    default: {
      presc = I2C_PRE_SM;
      scll = I2C_TSCLL_100K/I2C_TCLK_SM-1;
      sclh = I2C_TSCLH_100K/I2C_TCLK_SM-1;
      tsdadel = I2C_TSDADEL_SM/I2C_TCLK_SM;
      tscldel = I2C_TSCLDEL_SM/I2C_TCLK_SM-1;
      inst->scl_freq = I2C_FSCL_100KHZ;
      break;
    }
  }

  if (presc > 0xf) presc = 0xf;

  if (scll < 0) scll = 0;
  if (scll > 0xff) scll = 0xff;

  if (sclh < 0) sclh = 0;
  if (sclh > 0xff) sclh = 0xff;

  if (tsdadel > 0xf) tsdadel = 0xf;

  if (tscldel < 0)  tscldel = 0;
  if (tscldel > 0xf) tscldel = 0xf;

  inst->port->TIMINGR = (scll<<I2C_TIMINGR_SCLL_Pos) | (sclh<<I2C_TIMINGR_SCLH_Pos) |
                        (tsdadel<<I2C_TIMINGR_SDADEL_Pos) | (tscldel<<I2C_TIMINGR_SCLDEL_Pos) |
                        (presc<<I2C_TIMINGR_PRESC_Pos );

}

void i2c_init(i2c_t* inst)
{
  IRQn_Type irq;
  IRQn_Type irq_er;

  inst->tag = (uint32_t) inst;

//  RCC->CFGR3 |= RCC_CFGR3_I2C1SW;

  if (inst->port == I2C1)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_I2C1EN;

    irq = I2C1_EV_IRQn;
    irq_er = I2C1_ER_IRQn;

    i2c_irq[0] = inst;

    if ( (inst->options & 1) == 1) // dma drive
    {
      inst->dma_tx = dma_get(DMA_ID_I2C1_TX, 0);
      inst->dma_rx = dma_get(DMA_ID_I2C1_RX, 0);
    }
  }

  if (inst->port == I2C2)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_I2C2EN;

    irq = I2C2_EV_IRQn;
    irq_er = I2C2_ER_IRQn;

    i2c_irq[1] = inst;

    if ( (inst->options & 1) == 1) // dma drive
    {
      inst->dma_tx = dma_get(DMA_ID_I2C2_TX, 0);
      inst->dma_rx = dma_get(DMA_ID_I2C2_RX, 0);
    }
  }

  if (inst->port == I2C3)
  {
    RCC->APB1ENR1 |= RCC_APB1ENR1_I2C3EN;

    irq = I2C3_EV_IRQn;
    irq_er = I2C3_ER_IRQn;

    i2c_irq[2] = inst;

    if ( (inst->options & 1) == 1) // dma drive
    {
      inst->dma_tx = dma_get(DMA_ID_I2C3_TX, 0);
      inst->dma_rx = dma_get(DMA_ID_I2C3_RX, 0);
    }
  }

#ifdef RCC_APB1ENR2_I2C4EN
  if (inst->port == I2C4)
  {
    RCC->APB1ENR2 |= RCC_APB1ENR2_I2C4EN;

    irq = I2C4_EV_IRQn;
    irq_er = I2C4_ER_IRQn;

    i2c_irq[3] = inst;

    if ( (inst->options & 1) == 1) // dma drive
    {
      inst->dma_tx = dma_get(DMA_ID_I2C4_TX, 0);
      inst->dma_rx = dma_get(DMA_ID_I2C4_RX, 0);
    }
  }
#endif

  i2c_set_clk(inst, inst->scl_freq);


  if ( (inst->options & 1) == 0) // int drive
  {
  }

  if ( (inst->options & 1) == 1) // dma drive
  {
  }

  NVIC_EnableIRQ(irq);
  NVIC_EnableIRQ(irq_er);
}


void i2c_irq_handler(i2c_t* inst)
{
  uint16_t block_size;
  uint32_t wrn;
  uint32_t isr;

  isr = inst->port->ISR;

  if (isr & (I2C_ISR_BERR | I2C_ISR_ARLO | I2C_ISR_OVR)) // bus error: abort transfer
  {
    inst->port->ICR = I2C_ICR_BERRCF | I2C_ICR_ARLOCF | I2C_ICR_OVRCF;
    i2c_reset(inst);
    if (isr & I2C_ISR_BERR) inst->error = I2C_ERROR_BUS_ERROR;
    else if (isr & I2C_ISR_ARLO) inst->error = I2C_ERROR_ARBIT_LOST;
    else inst->error = I2C_ERROR_OVERRUN;
    if (inst->tx_handler) inst->tx_handler(inst->tag);
    return;
  }

  if (inst->port->ISR & I2C_ISR_TCR)
  {
    inst->size = inst->size - 255;

    wrn =  inst->port->CR2 & I2C_CR2_RD_WRN;

    if (inst->size > 255)
    {
      block_size = 255;

      inst->port->CR2 = ( (inst->addr << 1) << I2C_CR2_SADD_Pos) | wrn | block_size<<I2C_CR2_NBYTES_Pos | I2C_CR2_AUTOEND | I2C_CR2_RELOAD;
    } else
    {
      block_size = inst->size;

      inst->port->CR2 = ( (inst->addr << 1) << I2C_CR2_SADD_Pos) | wrn | block_size<<I2C_CR2_NBYTES_Pos | I2C_CR2_AUTOEND;
    }
  }

  if ( (inst->options & 1) == 0) // int drive
  {
    if (inst->port->ISR & I2C_ISR_TXIS)
    {
       inst->port->TXDR = inst->buf[inst->buf_cnt++];
    }

    if (inst->port->ISR & I2C_ISR_RXNE)
    {
       inst->buf[inst->buf_cnt++] = inst->port->RXDR;
    }
  }

  if (inst->port->ISR & I2C_ISR_STOPF)
  {
    inst->error = 0;

    if (inst->port->ISR & I2C_ISR_NACKF) inst->error = I2C_ERROR_NOTACK;

    inst->port->CR1 = 0;

    inst->busy = 0;

    if (inst->tx_handler) inst->tx_handler(inst->tag);
  }
}

void i2c_write_block(i2c_t* inst, uint8_t* buf, uint16_t size)
{
  uint8_t reload;
  uint16_t block_size;

  inst->error = 0;
  inst->buf_cnt = 0;
  inst->buf = buf;
  inst->size = size;

  inst->port->CR1 = I2C_CR1_STOPIE | I2C_CR1_TCIE | I2C_CR1_ERRIE;

  if (size > 255)
  {
    reload = 1;
    block_size = 255;
  } else
  {
    reload = 0;
    block_size = size;
  }

  if ( (inst->options & 1) == 0) // int drive
  {
    inst->port->CR1 |= I2C_CR1_TXIE;
  }

  if ( (inst->options & 1) == 1) // dma drive
  {
    inst->port->CR1 |= I2C_CR1_TXDMAEN;

    inst->dma_tx->CCR   = 0;
    inst->dma_tx->CNDTR = size;
    inst->dma_tx->CMAR  = (uint32_t) buf;
    inst->dma_tx->CPAR  = (uint32_t)&inst->port->TXDR;
    inst->dma_tx->CCR = (DMA_CCR_MINC |  DMA_CCR_PSIZE_1*0 | DMA_CCR_DIR  | DMA_CCR_TCIE*0 | DMA_CCR_EN);
  }

  inst->busy = 1;

  inst->port->CR1 |= I2C_CR1_PE;

  inst->port->CR2 = ( (inst->addr << 1) << I2C_CR2_SADD_Pos) | I2C_CR2_RD_WRN*0 | block_size<<I2C_CR2_NBYTES_Pos | I2C_CR2_AUTOEND | I2C_CR2_START | (reload*I2C_CR2_RELOAD);
}

void i2c_read_block(i2c_t* inst, uint8_t* buf, uint16_t size)
{
  uint8_t reload;
  uint16_t block_size;

  inst->error = 0;
  inst->buf_cnt = 0;
  inst->buf = buf;
  inst->size = size;

  inst->port->CR1 = I2C_CR1_STOPIE | I2C_CR1_TCIE | I2C_CR1_ERRIE;

  if (size > 255)
  {
    reload = 1;
    block_size = 255;
  } else
  {
    reload = 0;
    block_size = size;
  }

  if ( (inst->options & 1) == 0) // int drive
  {
    inst->port->CR1 |= I2C_CR1_RXIE;
  }

  if ( (inst->options & 1) == 1) // dma drive
  {
    inst->port->CR1 |= I2C_CR1_RXDMAEN;

    inst->dma_rx->CCR   = 0;
    inst->dma_rx->CNDTR = size;
    inst->dma_rx->CMAR  = (uint32_t) buf;
    inst->dma_rx->CPAR  = (uint32_t)&inst->port->RXDR;
    inst->dma_rx->CCR = (DMA_CCR_MINC |  DMA_CCR_PSIZE_1*0 | DMA_CCR_DIR*0  | DMA_CCR_TCIE*0 | DMA_CCR_EN);
  }

  inst->busy = 1;

  inst->port->CR1 |= I2C_CR1_PE;

  inst->port->CR2 = ( (inst->addr << 1) << I2C_CR2_SADD_Pos) | I2C_CR2_RD_WRN*1 | block_size<<I2C_CR2_NBYTES_Pos | I2C_CR2_AUTOEND | I2C_CR2_START | (reload*I2C_CR2_RELOAD);
}

void i2c_reset(i2c_t* inst)
{
  if (inst->dma_tx) inst->dma_tx->CCR = 0;
  if (inst->dma_rx) inst->dma_rx->CCR = 0;
  inst->port->CR1 = 0; // PE = 0: reset of I2C state machine and flags
  (void) inst->port->CR1; // PE must stay 0 at least 3 APB clocks
  (void) inst->port->CR1;
  (void) inst->port->CR1;
  inst->error = 0;
  inst->buf_cnt = 0;
  inst->busy = 0;
}

void I2C1_EV_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[0]);
}

void I2C2_EV_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[1]);
}

void I2C3_EV_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[2]);
}

void I2C1_ER_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[0]);
}

void I2C2_ER_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[1]);
}

void I2C3_ER_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[2]);
}

#ifdef RCC_APB1ENR2_I2C4EN
void I2C4_EV_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[3]);
}

void I2C4_ER_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[3]);
}
#endif

