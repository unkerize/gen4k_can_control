//---------------------------------------------------------------------------
#include "system.h"
#include "dma.h"
//---------------------------------------------------------------------------
fptr dma_handler[DMA_CHAN_NUM];
uint8_t dma_counter;
//---------------------------------------------------------------------------
void DMA1_Channel1_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF1)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF1;
    if (dma_handler[0]) dma_handler[0]();
  }
}

void DMA1_Channel2_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF2)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF2;
    if (dma_handler[1]) dma_handler[1]();
  }
}

void DMA1_Channel3_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF3)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF3;
    if (dma_handler[2]) dma_handler[2]();
  }
}

void DMA1_Channel4_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF4)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF4;
    if (dma_handler[3]) dma_handler[3]();
  }
}

void DMA1_Channel5_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF5)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF5;
    if (dma_handler[4]) dma_handler[4]();
  }
}

void DMA1_Channel6_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF6)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF6;
    if (dma_handler[5]) dma_handler[5]();
  }
}

void DMA1_Channel7_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF7)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF7;
    if (dma_handler[6]) dma_handler[6]();
  }
}

void DMA1_Channel8_IRQHandler(void)
{
  if (DMA1->ISR & DMA_ISR_TCIF8)
  {
    DMA1->IFCR = DMA_IFCR_CTCIF8;
    if (dma_handler[7]) dma_handler[7]();
  }
}

void DMA2_Channel1_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF1)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF1;
    if (dma_handler[8]) dma_handler[8]();
  }
}

void DMA2_Channel2_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF2)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF2;
    if (dma_handler[9]) dma_handler[9]();
  }
}

void DMA2_Channel3_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF3)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF3;
    if (dma_handler[10]) dma_handler[10]();
  }
}

void DMA2_Channel4_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF4)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF4;
    if (dma_handler[11]) dma_handler[11]();
  }
}

void DMA2_Channel5_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF5)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF5;
    if (dma_handler[12]) dma_handler[12]();
  }
}

void DMA2_Channel6_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF6)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF6;
    if (dma_handler[13]) dma_handler[13]();
  }
}

void DMA2_Channel7_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF7)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF7;
    if (dma_handler[14]) dma_handler[14]();
  }
}

void DMA2_Channel8_IRQHandler(void)
{
  if (DMA2->ISR & DMA_ISR_TCIF8)
  {
    DMA2->IFCR = DMA_IFCR_CTCIF8;
    if (dma_handler[15]) dma_handler[15]();
  }
}
//---------------------------------------------------------------------------
DMA_Channel_TypeDef* dma_get(uint16_t perif_id, fptr handler)
{
  uint32_t adr;

  DMAMUX_Channel_TypeDef* dma_mux;
  DMA_Channel_TypeDef*  dma_chan;

  if (dma_counter == DMA_CHAN_NUM) return 0;

  adr = (uint32_t)DMAMUX1_Channel0 + 4*dma_counter;

  dma_mux = (DMAMUX_Channel_TypeDef*) adr;

  dma_mux->CCR = perif_id;

  dma_handler[dma_counter] = handler;

  if (dma_counter < 8)  adr = (uint32_t)DMA1_Channel1 + dma_counter*0x14;
  if (dma_counter >= 8) adr = (uint32_t)DMA2_Channel1 + (dma_counter-8)*0x14;

  dma_chan = (DMA_Channel_TypeDef*) adr;

  dma_counter++;

  return dma_chan;
}

DMA_Channel_TypeDef* dma_get_chan(uint8_t chan, fptr handler)
{
  return 0;
}


void dma_init(void)
{
  RCC->AHB1ENR  |= RCC_AHB1ENR_DMA1EN;
  RCC->AHB1ENR  |= RCC_AHB1ENR_DMA2EN;

  NVIC_EnableIRQ(DMA1_Channel1_IRQn);
  NVIC_EnableIRQ(DMA1_Channel2_IRQn);
  NVIC_EnableIRQ(DMA1_Channel3_IRQn);
  NVIC_EnableIRQ(DMA1_Channel4_IRQn);
  NVIC_EnableIRQ(DMA1_Channel5_IRQn);
  NVIC_EnableIRQ(DMA1_Channel6_IRQn);
  NVIC_EnableIRQ(DMA1_Channel7_IRQn);
  NVIC_EnableIRQ(DMA1_Channel8_IRQn);

  NVIC_EnableIRQ(DMA2_Channel1_IRQn);
  NVIC_EnableIRQ(DMA2_Channel2_IRQn);
  NVIC_EnableIRQ(DMA2_Channel3_IRQn);
  NVIC_EnableIRQ(DMA2_Channel4_IRQn);
  NVIC_EnableIRQ(DMA2_Channel5_IRQn);
  NVIC_EnableIRQ(DMA2_Channel6_IRQn);
  NVIC_EnableIRQ(DMA2_Channel7_IRQn);
  NVIC_EnableIRQ(DMA2_Channel8_IRQn);
}
//---------------------------------------------------------------------------
