//---------------------------------------------------------------------------
#ifndef _HKSYS_I2C_DRV_F0_H
#define _HKSYS_I2C_DRV_F0_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
// dev // usual
#if defined (STM32F030x6) || \
    defined (STM32F030x8) || \
    defined (STM32F030xC)
  #include "i2c_drv_f030.h"
#endif

#if defined (STM32F070x6) || \
    defined (STM32F070xB)
//    defined (STM32F051x8) || \
//    defined (STM32F031x6) || \
//    defined (STM32F058xx) || \
//    defined (STM32F038xx)

//  #include "clk_drv_f030_f070.h"
#endif
//---------------------------------------------------------------------------
// dev // rare
#if defined (STM32F071xB) || \
    defined (STM32F072xB) || \
    defined (STM32F078xx) || \
    defined (STM32F042x6) || \
    defined (STM32F048xx) || \
    defined (STM32F091xC) || \
    defined (STM32F098xx)

//  #include "clk_drv_f070.h"
#endif
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_I2C_DRV_F0_H
