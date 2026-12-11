
#include "system.h"
#include "dma.h"

const uint8_t dma_perif_chan[DMA_PERIF_NUM] =
{
// DMA_ID_ADC <0>
#if REMAP_DMA_ADC == 1
   1,  // ch_2
#else
   0,  // ch_1
#endif

// DMA_ID_USART1_TX <1>
#if REMAP_DMA_USART1_TX == 1
   3,  // ch_4
#else
   1,  // ch_2
#endif

// DMA_ID_USART1_RX <2>
#if REMAP_DMA_USART1_RX == 1
   4,  // ch_5
#else
   2,  // ch_3
#endif

// DMA_ID_SPI1_TX <3>
   2,  // ch_3

// DMA_ID_SPI1_RX <4>
   1,  // ch_2

// DMA_ID_USART2_TX <5>
   3,  // ch_4

// DMA_ID_USART2_RX <6>
   4,  // ch_5

// DMA_ID_SPI2_TX <7>
   4,  // ch_5

// DMA_ID_SPI2_RX <8>
   3,  // ch_4

//DMA_ID_I2C1_TX   9
   1, // ch2

// DMA_ID_I2C1_RX   10
   2, //ch3

//DMA_ID_I2C2_TX   11
   3, //ch4

// DMA_ID_I2C2_RX   12
   4 //ch5
};

const DMA_Channel_TypeDef* dma_chan[DMA_CHAN_NUM] =
{
   DMA1_Channel1,
   DMA1_Channel2,
   DMA1_Channel3,
   DMA1_Channel4,
   DMA1_Channel5
};

fptr    dma_irq_handler[DMA_CHAN_NUM];
uint8_t dma_info[DMA_CHAN_NUM];

DMA_Channel_TypeDef* dma_get_chan(uint8_t chan, fptr handler)
{
  if (chan > (DMA_CHAN_NUM-1) ) return 0;

  if (dma_info[chan]) return 0; // chan is busy

  dma_info[chan] |= 1; // tag chan as "used"

  dma_irq_handler[chan] = handler;

  return (DMA_Channel_TypeDef*) dma_chan[chan];
}

DMA_Channel_TypeDef* dma_get(uint16_t perif_id, fptr handler)
{
  uint8_t chan;

  if (perif_id > (DMA_PERIF_NUM-1) ) return 0;

  chan = dma_perif_chan[perif_id]; // get chan

  if (dma_info[chan]) return 0; // chan is busy

  dma_info[chan] |= 1; // tag chan as "used"

  dma_irq_handler[chan] = handler;

  return (DMA_Channel_TypeDef*) dma_chan[chan];
}

void dma_init(void)
{
  RCC->AHBENR  |= RCC_AHBENR_DMA1EN;

  NVIC_EnableIRQ(DMA1_Channel1_IRQn);
  NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);
  NVIC_EnableIRQ(DMA1_Channel4_5_IRQn);
}


void DMA1_Channel1_IRQHandler(void)
{
  if (dma_irq_handler[0]) dma_irq_handler[0]();
  DMA1->IFCR = DMA_IFCR_CTCIF1;
}

void DMA1_Channel2_3_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF2) {if (dma_irq_handler[1]) dma_irq_handler[1](); DMA1->IFCR = DMA_IFCR_CTCIF2;}

  if (DMA1->ISR & DMA_ISR_TCIF3) {if (dma_irq_handler[2]) dma_irq_handler[2](); DMA1->IFCR = DMA_IFCR_CTCIF3;}
}

void DMA1_Channel4_5_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF4) {if (dma_irq_handler[3]) dma_irq_handler[3](); DMA1->IFCR = DMA_IFCR_CTCIF4;}

  if (DMA1->ISR & DMA_ISR_TCIF5) {if (dma_irq_handler[4]) dma_irq_handler[4](); DMA1->IFCR = DMA_IFCR_CTCIF5;}
}

