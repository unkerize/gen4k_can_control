#include "system.h"
#include "dma.h"
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// G4
// 12 Chan
#if defined (STM32G431xx) || \
    defined (STM32G441xx)
  #include "g4\dma_drv_g4_12c.c"
#endif

// 16 Chan
#if defined (STM32G471xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx) || \
    defined (STM32GBK1CB) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)

  #include "g4\dma_drv_g4_16c.c"
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
