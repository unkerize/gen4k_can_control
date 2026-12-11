#ifndef _HKSYS_DMA_DRV_F103_H
#define _HKSYS_DMA_DRV_F103_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
#include "remap.h"
//---------------------------------------------------------------------------
//------------------------
#define DMA_ID_ADC       0
#define DMA_ID_USART1_TX 1
#define DMA_ID_USART1_RX 2
#define DMA_ID_SPI1_TX   3
#define DMA_ID_SPI1_RX   4
#define DMA_ID_USART2_TX 5
#define DMA_ID_USART2_RX 6
#define DMA_ID_SPI2_TX   7
#define DMA_ID_SPI2_RX   8
#define DMA_ID_USART3_TX 9
#define DMA_ID_USART3_RX 10

#define DMA_PERIF_NUM    11
#define DMA_CHAN_NUM     7
//------------------------
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_DMA_DRV_F103_H
