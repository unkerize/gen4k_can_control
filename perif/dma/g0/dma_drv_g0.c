#include "system.h"
//---------------------------------------------------------------------------
//----------------------------------------------------
#if defined (STM32G030xx)
  #include "dma_drv_g030.c"
#endif

#if  defined (STM32G050xx) || defined (STM32G070xx)
  #include "dma_drv_g050.c"
#endif

#if  defined (STM32G0B0xx)
  #include "dma_drv_g0b0.c"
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
