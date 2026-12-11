#include "system.h"
#include "remap.h"
//---------------------------------------------------------------------------
//----------------------------------------------------
#if defined (STM32F030x6) || \
    defined (STM32F030x8) || \
    defined (STM32F030xC) || \
    defined (STM32F070x6) || \
    defined (STM32F070xB)
    
    #include "remap_drv_f030_f070.c"
#endif
//----------------------------------------------------
#if defined (STM32F051x8) || \
    defined (STM32F031x6) || \
    defined (STM32F058xx) || \
    defined (STM32F038xx) || \
    defined (STM32F042x6) || \
    defined (STM32F048xx)
//  #include "remap_drv_f051.c"
#endif
//----------------------------------------------------
#if defined (STM32F071xB) || \
    defined (STM32F072xB) || \
    defined (STM32F078xx)
//  #include "remap_drv_f070.c"
#endif
//----------------------------------------------------
#if defined (STM32F091xC) || defined (STM32F098xx)
//  #include "remap_drv_f090.c"
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
/*
void remap_init(void)
{
#ifdef REMAP_DMA_USART1
  SYSCFG->CFGR1 |= SYSCFG_CFGR1_USART1TX_DMA_RMP | SYSCFG_CFGR1_USART1RX_DMA_RMP;
#endif

#ifdef REMAP_DMA_ADC
  SYSCFG->CFGR1 |= SYSCFG_CFGR1_ADC_DMA_RMP;
#endif
}
*/
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
