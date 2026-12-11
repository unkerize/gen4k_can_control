//---------------------------------------------------------------------------
// I2C
#include "system.h"
#include "i2c.h"
#include "dma.h"
#include "pins.h"
//---------------------------------------------------------------------------
#if defined(STM32F030x6)
 #define I2C_DEV_NUM 1
#elif (defined(STM32F030x8) || defined(STM32F030xC) )
 #define I2C_DEV_NUM 2
#else
 #error "I2C device undefined"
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

  inst->tag = (uint32_t) inst;

  RCC->CFGR3 |= RCC_CFGR3_I2C1SW;

  if (inst->port == I2C1)
  {
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;

    irq = I2C1_IRQn;

    i2c_irq[0] = inst;

    if ( (inst->options & 1) == 1) // dma drive
    {
      inst->dma_tx = dma_get(DMA_ID_I2C1_TX, 0);
      inst->dma_rx = dma_get(DMA_ID_I2C1_RX, 0);
    }
  }

#if (defined(STM32F030x8) || defined(STM32F030xC) ) // 2 i2c
  if (inst->port == I2C2)
  {
    RCC->APB1ENR |= RCC_APB1ENR_I2C2EN;

    irq = I2C2_IRQn;

    i2c_irq[1] = inst;

    if ( (inst->options & 1) == 1) // dma drive
    {
      inst->dma_tx = dma_get(DMA_ID_I2C2_TX, 0);
      inst->dma_rx = dma_get(DMA_ID_I2C2_RX, 0);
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
}


void i2c_irq_handler(i2c_t* inst)
{
  uint16_t block_size;
  uint32_t wrn;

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

  inst->port->CR1 = I2C_CR1_STOPIE | I2C_CR1_TCIE;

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

  inst->port->CR1 = I2C_CR1_STOPIE |  I2C_CR1_TCIE;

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
  inst->port->CR1 = 0;
  inst->error = 0;
  inst->buf_cnt = 0;
}


void I2C1_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[0]);
}

#if (defined(STM32F030x8) || defined(STM32F030xC) ) // 2 i2c
void I2C2_IRQHandler(void)
{
  i2c_irq_handler(i2c_irq[1]);
}
#endif






