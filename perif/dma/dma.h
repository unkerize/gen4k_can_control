//---------------------------------------------------------------------------
// usage:
// dma_chan = dma_get(dma_id, handler)
//  dma_id = perif_id, if perif is known
//  amd_id = chan << 16, if pass dma channel. chan = 1..n
//  - dma_chan = 0, if chan is used
//  - if handler != 0, handler added to irq_list, nvic_irq enabled
//---------------------------------------------------------------------------
#ifndef _HK_DMA_H
#define _HK_DMA_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
#include "dma_drv.h"
//---------------------------------------------------------------------------
DMA_Channel_TypeDef* dma_get_chan(uint8_t chan, fptr handler);
DMA_Channel_TypeDef* dma_get(uint16_t perif_id, fptr handler);
void dma_set_mux(DMA_Channel_TypeDef* dma_inst, uint16_t perif_id);
void dma_init(void);

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_DMA_H

