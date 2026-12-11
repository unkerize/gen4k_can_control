//---------------------------------------------------------------------------
#include "system.h"
#include "dma.h"
//---------------------------------------------------------------------------
fptr dma_handler[DMA_CHAN_NUM];
uint8_t dma_counter;
//---------------------------------------------------------------------------
void DMA1_Channel1_IRQHandler(void)
{
  if (DMA1->ISR & (0x02 << 0))
  {
    DMA1->IFCR = DMA_IFCR_CTCIF1;
    if (dma_handler[0]) dma_handler[0]();
  }
}

void DMA1_Channel2_3_IRQHandler(void)
{
  if (DMA1->ISR & (0x02 << 4)) {DMA1->IFCR = DMA_IFCR_CTCIF2; if (dma_handler[1]) dma_handler[1]();}
  if (DMA1->ISR & (0x02 << 8)) {DMA1->IFCR = DMA_IFCR_CTCIF3; if (dma_handler[2]) dma_handler[2]();}
}

void DMA1_Ch4_5_DMAMUX1_OVR_IRQHandler(void)
{
  if (DMA1->ISR & (0x02 << 12)) {DMA1->IFCR = DMA_IFCR_CTCIF4; if (dma_handler[3]) dma_handler[3]();}
  if (DMA1->ISR & (0x02 << 16)) {DMA1->IFCR = DMA_IFCR_CTCIF5; if (dma_handler[4]) dma_handler[4]();}
}

DMA_Channel_TypeDef* dma_get(uint16_t perif_id, fptr handler)
{
  DMAMUX_Channel_TypeDef* dma_mux;
  DMA_Channel_TypeDef*  dma_chan;

  if (dma_counter == DMA_CHAN_NUM) return 0;

  dma_handler[dma_counter] = handler;

  dma_chan = (DMA_Channel_TypeDef*) ( (uint32_t)DMA1_Channel1 + dma_counter*0x14);

  if (perif_id)
  {
    dma_mux = (DMAMUX_Channel_TypeDef*) ( (uint32_t)DMAMUX1_Channel0 + 4*dma_counter);

    dma_mux->CCR = perif_id;
  }

  dma_counter++;

  return dma_chan;
}

void dma_set_mux(DMA_Channel_TypeDef* dma_inst, uint16_t perif_id)
{
  uint16_t dma_indx;
  DMAMUX_Channel_TypeDef* dma_mux;

  dma_indx = (  (uint32_t) dma_inst - (uint32_t) DMA1_Channel1)/0x14;

  dma_mux =  (DMAMUX_Channel_TypeDef*) ( (uint32_t) DMAMUX1_Channel0 + 4*dma_indx);

  dma_mux->CCR = perif_id;
}

DMA_Channel_TypeDef* dma_get_chan(uint8_t chan, fptr handler)
{
  return 0;
}


void dma_init(void)
{
  RCC->AHBENR  |= RCC_AHBENR_DMA1EN;

  NVIC_EnableIRQ(DMA1_Channel1_IRQn);
  NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);
  NVIC_EnableIRQ(DMA1_Ch4_5_DMAMUX1_OVR_IRQn);
}
//---------------------------------------------------------------------------
