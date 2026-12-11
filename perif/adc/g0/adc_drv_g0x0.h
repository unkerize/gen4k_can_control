//---------------------------------------------------------------------------
#ifndef _HKSYS_ADC_DRV_G0X0_H
#define _HKSYS_ADC_DRV_G0X0_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define  ADC_MAX_CHN 19

#define  ADC_CLK_RCC    0 // RCC_ADC_CLK: default SYSCLK. [HSI16, PLLP]
#define  ADC_CLK_PCLK_2 1 // PCLK/2
#define  ADC_CLK_PCLK_4 2 // PCLK/4
#define  ADC_CLK_PCLK   2 // PCLK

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
#define ADC_VREF_CHAN  13
#define ADC_VREF_VCC   3000 // mV

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_ADC_DRV_G0X0_H
//---------------------------------------------------------------------------
