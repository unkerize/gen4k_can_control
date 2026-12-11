//---------------------------------------------------------------------------
#ifndef _HKSYS_CHIPSEL_H
#define _HKSYS_CHIPSEL_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "config.h"
//---------------------------------------------------------------------------
// F0
#if defined (STM32F030x6) || \
    defined (STM32F030x8) || \
    defined (STM32F030xC) || \
    defined (STM32F070x6) || \
    defined (STM32F070xB) || \
    defined (STM32F031x6) || \
    defined (STM32F051x8) || \
    defined (STM32F071xB) || \
    defined (STM32F091xC) || \
    defined (STM32F042x6) || \
    defined (STM32F072xB) || \
    defined (STM32F038xx) || \
    defined (STM32F048xx) || \
    defined (STM32F058xx) || \
    defined (STM32F078xx) || \
    defined (STM32F098xx)

  #include "stm32f0xx.h"
#endif
//---------------------------------------------------------------------------
// G0
#if defined (STM32G030xx) || \
    defined (STM32G031xx) || \
    defined (STM32G041xx) || \
    defined (STM32G050xx) || \
    defined (STM32G051xx) || \
    defined (STM32G061xx) || \
    defined (STM32G070xx) || \
    defined (STM32G071xx) || \
    defined (STM32G081xx) || \
    defined (STM32G0B0xx) || \
    defined (STM32G0B1xx) || \
    defined (STM32G0C1xx)

  #include "stm32g0xx.h"
#endif
//---------------------------------------------------------------------------
// F1
#if defined (STM32F10X_LD)    || \
    defined (STM32F10X_MD)    || \
    defined (STM32F10X_HD)    || \
    defined (STM32F10X_XL)    || \
    defined (STM32F10X_CL)    || \
    defined (STM32F10X_LD_VL) || \
    defined (STM32F10X_MD_VL) || \
    defined (STM32F10X_HD_VL)
  #include "stm32f10x.h"
#endif
//---------------------------------------------------------------------------
// F3
#if defined (STM32F301x8) || \
    defined (STM32F302x8) || \
    defined (STM32F302xC) || \
    defined (STM32F302xE) || \
    defined (STM32F303x8) || \
    defined (STM32F303xC) || \
    defined (STM32F303xE) || \
    defined (STM32F373xC) || \
    defined (STM32F334x8) || \
    defined (STM32F318xx) || \
    defined (STM32F328xx) || \
    defined (STM32F358xx) || \
    defined (STM32F378xx) || \
    defined (STM32F398xx)

  #include "stm32f3xx.h"
#endif
//---------------------------------------------------------------------------
// G4
#if defined (STM32G431xx) || \
    defined (STM32G441xx) || \
    defined (STM32G471xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx) || \
    defined (STM32GBK1CB) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)

  #include "stm32g4xx.h"
#endif
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_CHIPSEL_H
