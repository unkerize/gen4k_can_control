
#include "system.h"
#include "dma.h"

const uint8_t dma_perif_chan[DMA_PERIF_NUM] =
{
// DMA_ID_ADC <0>
   0,  // ch_1

// DMA_ID_USART1_TX <1>
   3,  // ch_4

// DMA_ID_USART1_RX <2>
   4,  // ch_5

// DMA_ID_SPI1_TX  <3>
   2,  // ch_3

// DMA_ID_SPI1_RX <4>
   1,  // ch_2

// DMA_ID_USART2_TX <5>
   6,  // ch_7

// DMA_ID_USART2_RX <6>
   5,  // ch_6

// DMA_ID_SPI2_TX <7>
   4,  // ch_5

// DMA_ID_SPI2_RX <8>
   3,  // ch_4

// DMA_ID_USART3_TX <9>
   1,  // ch 2
   
// DMA_ID_USART3_RX <10>
   2   // 3
};

const DMA_Channel_TypeDef* dma_chan[DMA_CHAN_NUM] =
{
   DMA1_Channel1,
   DMA1_Channel2,
   DMA1_Channel3,
   DMA1_Channel4,
   DMA1_Channel5,
   DMA1_Channel6,
   DMA1_Channel7
};

const IRQn_Type dma_irqn[DMA_CHAN_NUM] =
{
  DMA1_Channel1_IRQn,
  DMA1_Channel2_IRQn,
  DMA1_Channel3_IRQn,
  DMA1_Channel4_IRQn,
  DMA1_Channel5_IRQn,
  DMA1_Channel6_IRQn,
  DMA1_Channel7_IRQn
};

fptr dma_irq_handler[DMA_CHAN_NUM];
uint32_t dma_info[DMA_CHAN_NUM];

DMA_Channel_TypeDef* dma_get_chan(uint8_t chan, fptr handler)
{
  if (chan > (DMA_CHAN_NUM-1) ) return 0;

  if (dma_info[chan]) return 0; // chan is busy

  dma_info[chan] |= 1; // tag chan as "used"

  dma_irq_handler[chan] = handler;

  if (handler) NVIC_EnableIRQ(dma_irqn[chan]);

  return (DMA_Channel_TypeDef*) dma_chan[chan];
}

DMA_Channel_TypeDef* dma_get_id(uint8_t perif_id, fptr handler)
{
  uint8_t chan;

  if (perif_id > (DMA_PERIF_NUM-1) ) return 0;

  chan = dma_perif_chan[perif_id]; // get chan

  if (dma_info[chan]) return 0; // chan is busy

  dma_info[chan] |= 1; // tag chan as "used"

  dma_irq_handler[chan] = handler;

  if (handler) NVIC_EnableIRQ(dma_irqn[chan]);

  return (DMA_Channel_TypeDef*) dma_chan[chan];
}

void dma_init(void)
{
  RCC->AHBENR  |= RCC_AHBENR_DMA1EN;
}

void DMA1_Channel1_IRQHandler(void)
{
  dma_irq_handler[0]();
  DMA1->IFCR = DMA_IFCR_CTCIF1;
}

void DMA1_Channel2_IRQHandler(void)
{
  dma_irq_handler[1]();
  DMA1->IFCR = DMA_IFCR_CTCIF2;
}

void DMA1_Channel3_IRQHandler(void)
{
  dma_irq_handler[2]();
  DMA1->IFCR = DMA_IFCR_CTCIF3;
}

void DMA1_Channel4_IRQHandler(void)
{
  dma_irq_handler[3]();
  DMA1->IFCR = DMA_IFCR_CTCIF4;
}

void DMA1_Channel5_IRQHandler(void)
{
  dma_irq_handler[4]();
  DMA1->IFCR = DMA_IFCR_CTCIF5;
}

void DMA1_Channel6_IRQHandler(void)
{
  dma_irq_handler[5]();
  DMA1->IFCR = DMA_IFCR_CTCIF6;
}

void DMA1_Channel7_IRQHandler(void)
{
  dma_irq_handler[6]();
  DMA1->IFCR = DMA_IFCR_CTCIF7;
}

