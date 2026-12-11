
#include "system.h"
#include "clk.h"
//---------------------------------------------------------------------------
// F1
#if defined (STM32F10X_LD) || defined (STM32F10X_MD) || \
    defined (STM32F10X_HD) || defined (STM32F10X_XL)
  #include "clk_drv_f103.c"
#endif
//-----------------------------------------------
#if defined (STM32F10X_CL)
  #include "clk_drv_f105.c"
#endif
//-----------------------------------------------
#if defined (STM32F10X_LD_VL ) || defined(STM32F10X_MD_VL) || defined(STM32F10X_HD_VL)
  #include "clk_drv_f107.c"
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
