//---------------------------------------------------------------------------
#ifndef _HKSYS_DMA_DRV_F030_H
#define _HKSYS_DMA_DRV_F030_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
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

#define DMA_ID_I2C1_TX   9
#define DMA_ID_I2C1_RX   10
#define DMA_ID_I2C2_TX   11
#define DMA_ID_I2C2_RX   12

#define DMA_PERIF_NUM    13
#define DMA_CHAN_NUM     5
//------------------------
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_DMA_DRV_F030_H
