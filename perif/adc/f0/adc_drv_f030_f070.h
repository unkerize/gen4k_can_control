//---------------------------------------------------------------------------
#ifndef _HKSYS_ADC_DRV_F030_F070H
#define _HKSYS_ADC_DRV_F030_F070H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define  ADC_MAX_CHN 18

#define  ADC_CLK_14M    0
#define  ADC_CLK_PCLK_2 1
#define  ADC_CLK_PCLK_4 2

#define ADC_VREF_CONST ( *( (uint16_t*)0x1FFFF7BA ) )
#define ADC_VREF_CHAN  17
#define ADC_VREF_VCC   3300 // mV

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _HKSYS_ADC_DRV_F030_F070H
//---------------------------------------------------------------------------
