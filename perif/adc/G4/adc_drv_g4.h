//---------------------------------------------------------------------------
#ifndef _HKSYS_ADC_DRV_G4_H
#define _HKSYS_ADC_DRV_G4_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
// 2 ADC
#if defined (STM32G431xx) || \
    defined (STM32G441xx)
  #define ADC_DEV_NUM 2
#endif

// 3 ADC
#if defined (STM32G471xx) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)

  #define ADC_DEV_NUM 3
#endif

// 5 ADC
#if defined (STM32G474xx) || \
    defined (STM32G484xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx)

  #define ADC_DEV_NUM 5
#endif

#if defined (STM32GBK1CB)
//  #include "adc_drv_g474.c"
#endif


#define  ADC_MAX_CHN 19

#define  ADC_CLK_RCC    0 // RCC_ADC_CLK
#define  ADC_CLK_HCLK_1 1 // HCLK/1
#define  ADC_CLK_HCLK_2 2 // HCLK/2
#define  ADC_CLK_HCLK_4 3 // HCLK/4

#define  ADC_PRESC_1    0  //
#define  ADC_PRESC_2    1  //
#define  ADC_PRESC_4    2  //
#define  ADC_PRESC_6    3  //
#define  ADC_PRESC_8    4  //
#define  ADC_PRESC_10   5  //
#define  ADC_PRESC_12   6  //
#define  ADC_PRESC_16   7  //
#define  ADC_PRESC_32   8  //
#define  ADC_PRESC_64   9  //
#define  ADC_PRESC_128  10 //
#define  ADC_PRESC_256  11 //

#define ADC_VREF_CONST ( *( (uint16_t*)0x1FFF75AA ) )
#define ADC_VREF_CHAN  18
#define ADC_VREF_VCC   3000 // mV

#define ADC_CLK_RCC_SYSCLK 2
#define ADC_CLK_RCC_PLL_P  1


//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_ADC_DRV_G4_H
//---------------------------------------------------------------------------
