//---------------------------------------------------------------------------
// F0XX
// dev
#if defined (STM32F030x6) || \
    defined (STM32F030x8) || \
    defined (STM32F030xC) || \
    defined (STM32F070x6) || \
    defined (STM32F070xB)

  #include "clk_drv_f030_f070.c"
#endif
//---------------------------------------------------------------------------
// dev // rare
#if defined (STM32F070x6) || (STM32F070xB) ||   \
    defined (STM32F071xB) || \
    defined (STM32F072xB) || \
    defined (STM32F078xx) || \
    defined (STM32F042x6) || \
    defined (STM32F048xx) || \
    defined (STM32F091xC) || \
    defined (STM32F098xx)

//  #include "clk_drv_f070.c"
#endif
//---------------------------------------------------------------------------
