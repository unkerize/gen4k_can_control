#ifndef _HKSYS_DMA_DRV_G4_H
#define _HKSYS_DMA_DRV_G4_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
// G4
#if defined (STM32G431xx) || \
    defined (STM32G441xx)

  #define DMA_CHAN_NUM 12
#endif

#if defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G471xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)

  #define DMA_CHAN_NUM 16
#endif

#if defined (STM32GBK1CB)
//  #include "dma_drv_g474.h"
#endif
//---------------------------------------------------------------------------
#define DMA_ID_ADC1      5
#define DMA_ID_ADC2      36
#define DMA_ID_ADC3      37
#define DMA_ID_ADC4      38
#define DMA_ID_ADC5      39

#define DMA_ID_DAC1_CH1  6
#define DMA_ID_DAC1_CH2  7
#define DMA_ID_DAC2_CH1  41
#define DMA_ID_DAC3_CH1  102
#define DMA_ID_DAC3_CH2  103
#define DMA_ID_DAC4_CH1  104
#define DMA_ID_DAC4_CH2  105

#define DMA_ID_USART1_RX 24
#define DMA_ID_USART1_TX 25
#define DMA_ID_USART2_RX 26
#define DMA_ID_USART2_TX 27
#define DMA_ID_USART3_RX 28
#define DMA_ID_USART3_TX 29
#define DMA_ID_USART4_RX 30
#define DMA_ID_USART4_TX 31
#define DMA_ID_USART5_RX 32
#define DMA_ID_USART5_TX 33

#define DMA_ID_SPI1_RX   10
#define DMA_ID_SPI1_TX   11
#define DMA_ID_SPI2_RX   12
#define DMA_ID_SPI2_TX   13
#define DMA_ID_SPI3_RX   14
#define DMA_ID_SPI3_TX   15
#define DMA_ID_SPI4_RX   106
#define DMA_ID_SPI4_TX   107

#define DMA_ID_I2C1_RX 16
#define DMA_ID_I2C1_TX 17
#define DMA_ID_I2C2_RX 18
#define DMA_ID_I2C2_TX 19
#define DMA_ID_I2C3_RX 20
#define DMA_ID_I2C3_TX 21
#define DMA_ID_I2C4_RX 22
#define DMA_ID_I2C4_TX 23
//------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_DMA_DRV_G4_H
