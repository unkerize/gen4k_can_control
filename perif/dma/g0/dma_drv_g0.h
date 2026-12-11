#ifndef _HKSYS_DMA_DRV_G0_H
#define _HKSYS_DMA_DRV_G0_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
// G0
#if defined (STM32G030xx)
  #include "dma_drv_g030.h"
#endif

#if  defined (STM32G050xx) || defined (STM32G070xx)
  #include "dma_drv_g050.h"
#endif

#if  defined (STM32G0B0xx)
  #include "dma_drv_g0b0.h"
#endif

#if defined (STM32G031xx) || \
    defined (STM32G041xx) || \
    defined (STM32G051xx) || \
    defined (STM32G061xx) || \
    defined (STM32G071xx) || \
    defined (STM32G081xx) || \
    defined (STM32G0B1xx) || \
    defined (STM32G0C1xx)
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_DMA_DRV_G0_H
