#ifndef _HKSYS_CLK_DRV_F1_H
#define _HKSYS_CLK_DRV_F1_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
// F1XX
// F1
#if defined (STM32F10X_LD) || defined (STM32F10X_MD) || \
    defined (STM32F10X_HD) || defined (STM32F10X_XL)
  #include "clk_drv_f103.h"
#endif
//-----------------------------------------------
#if defined (STM32F10X_CL)
  #include "clk_drv_f105.h"
#endif
//-----------------------------------------------
#if defined (STM32F10X_LD_VL ) || defined(STM32F10X_MD_VL) || defined(STM32F10X_HD_VL)
  #include "clk_drv_f107.h"
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_CLK_DRV_F1_H
