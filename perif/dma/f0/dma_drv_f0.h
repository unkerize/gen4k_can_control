#ifndef _HKSYS_DMA_DRV_F0_H
#define _HKSYS_DMA_DRV_F0_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
//-----------------------------------------------
#if defined (STM32F030x6) || \
    defined (STM32F030x8) || \
    defined (STM32F030xC)
  #include "dma_drv_f030.h"
#endif
    
#if defined (STM32F070x6) || \
    defined (STM32F070xB)
  #include "dma_drv_f070.h"
#endif
//-----------------------------------------------
#if defined (STM32F051x8) || \
    defined (STM32F031x6) || \
    defined (STM32F058xx) || \
    defined (STM32F038xx) || \
    defined (STM32F042x6) || \
    defined (STM32F048xx)
  #include "dma_drv_f051.h"
#endif
//-----------------------------------------------
#if defined (STM32F071xB) || \
    defined (STM32F072xB) || \
    defined (STM32F078xx)
  #include "dma_drv_f070.h"
#endif
//-----------------------------------------------
#if defined (STM32F091xC) || (STM32F098xx)
  #include "dma_drv_f090.h"
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_DMA_DRV_F0_H
