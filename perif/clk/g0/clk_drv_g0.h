//---------------------------------------------------------------------------
#ifndef _HKSYS_CLK_DRV_G0
#define _HKSYS_CLK_DRV_G0

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define CLK_HSI_FREQ (16*MHZ)
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// Check CLK OPTIONS
// CLK_SYS_SOURCE
#ifndef CLK_SYS_SOURCE
  #error "CLK_SYS_SOURCE undefined"
#endif

#if (CLK_SYS_SOURCE > 2)
  #error "CLK_SYS_SOURCE is out of range"
#endif

// CLKSYS -> [/CLK_AHB_DIV] -> CLKAHB
#ifndef CLK_AHB_DIV
  #error "CLK_SYS_AHB_DIV undefined"
#endif

// CLKAHB -> [/CLK_APB_DIV] -> CLKAPB
#ifndef CLK_APB_DIV
  #error "CLK_AHB_APB_DIV undefined"
#endif

#if (CLK_SYS_SOURCE == 1) || ( (CLK_SYS_SOURCE == 2) && (CLK_PLL_SOURCE == 1) )
  #ifndef CLK_HSE_FREQ
    #error "CLK_HSE_FREQ undefined"
  #endif

  #if (CLK_HSE_FREQ < (4*MHZ) ) || (CLK_HSE_FREQ > (48*MHZ) )
    #error "CLK_HSE_FREQ  is out of range"
  #endif
#endif
//---------------------------------------------------------------------------
#if (CLK_SYS_SOURCE == 2) // PLL
  #ifndef CLK_PLL_SOURCE
    #error "CLK_PLL_SOURCE undefined"
  #endif

  #if (CLK_PLL_SOURCE > 1)
    #error "CLK_PLL_SOURCE is out of range"
  #endif

  #ifndef CLK_PLL_MUL
    #error "CLK_PLL_MUL undefined"
  #endif

  #if (CLK_PLL_MUL < 8) || (CLK_PLL_MUL > 86)
    #error "CLK_PLL_MUL is out of range"
  #endif

  #ifndef CLK_PLL_PRE_DIV
    #error "CLK_PLL_PRE_DIV undefined"
  #endif

  #if (CLK_PLL_PRE_DIV < 1) || (CLK_PLL_PRE_DIV > 8)
    #error "CLK_PLL_PRE_DIV is out of range"
  #endif

  #ifndef CLK_PLLR_DIV
    #error "CLK_PLLR_DIV undefined"
  #endif

  #if (CLK_PLLR_DIV  < 2) || (CLK_PLLR_DIV  > 8)
    #error "CLK_PLLR_DIV is out of range"
  #endif


  #if (CLK_PLL_SOURCE == 0) // HSI
    #define  CLK_OSC_SOURCE (CLK_HSI)

    #define CLK_OSC_FREQ (CLK_HSI_FREQ)
    #define _PLL_OSC_MASK 2
  #endif

  #if (CLK_PLL_SOURCE == 1) // HSE
    #define CLK_OSC_SOURCE (CLK_HSE)
    #define CLK_OSC_FREQ (CLK_HSE_FREQ)
    #define _PLL_OSC_MASK 3
  #endif

  #define CLK_PLL_IN_FREQ (CLK_OSC_FREQ/CLK_PLL_PRE_DIV)

  #if (CLK_PLL_IN_FREQ < 2660000) || (CLK_PLL_IN_FREQ > 16000000)
    #error "CLK_PLL_IN_FREQ is out of range"
  #endif

  #define CLK_PLL_OUT_FREQ (CLK_PLL_IN_FREQ * CLK_PLL_MUL)

//  #if !defined(CLK_OVERCLOCKING_EN)
    #if (CLK_PLL_OUT_FREQ < 64000000) || (CLK_PLL_OUT_FREQ > 344000000)
      #error "CLK_PLL_OUT_FREQ is out of range"
    #endif
//  #endif

  #ifdef CLK_PLLP_DIV
    #if (CLK_PLLP_DIV < 2) || (CLK_PLLP_DIV > 32)
      #error "CLK_PLLP_DIV is out of range"
    #endif
    #define _CLK_PLLP_DIV_MASK (CLK_PLLP_DIV-1)
    #define _CLK_PLLP_EN (1)
    #define CLK_PLLP_FREQ (CLK_PLL_OUT_FREQ/CLK_PLLP_DIV)
    #if !defined(CLK_OVERCLOCKING_EN) && (CLK_PLLP_FREQ > 122000000)
      #error "CLK_PLLP_FREQ is out of range"
    #endif
  #else
    #define _CLK_PLLP_DIV_MASK (0)
    #define _CLK_PLLP_EN (0)
  #endif

  #ifdef CLK_PLLQ_DIV
    #if (CLK_PLLQ_DIV < 2) || (CLK_PLLQ_DIV > 8)
      #error "CLK_PLLQ_DIV is out of range"
    #endif
    #define _CLK_PLLQ_DIV_MASK (CLK_PLLQ_DIV-1)
    #define _CLK_PLLQ_EN (1)
    #define CLK_PLLQ_FREQ (CLK_PLL_OUT_FREQ/CLK_PLLQ_DIV)
    #if !defined(CLK_OVERCLOCKING_EN) &&  (CLK_PLLQ_FREQ > 128000000)
      #error "CLK_PLLQ_FREQ is out of range"
    #endif
  #else
    #define _CLK_PLLQ_DIV_MASK (0)
    #define _CLK_PLLQ_EN (0)
  #endif

  #define CLK_PLLR_FREQ (CLK_PLL_OUT_FREQ/CLK_PLLR_DIV)

  #if !defined(CLK_OVERCLOCKING_EN) &&  (CLK_PLLR_FREQ > 64000000)
    #error "CLK_PLLR_FREQ is out of range"
  #endif

  #define CLK_SYS_FREQ (CLK_PLLR_FREQ)

  #if !defined(CLK_OVERCLOCKING_EN) && (CLK_SYS_FREQ > 64*MHZ)
    #error "CLK_SYS_FREQ should be < 64 MHz"
  #endif

  #define _CLK_SYS_SOURCE_MASK 2
  #define _CLK_PLL_PRE_DIV_MASK (CLK_PLL_PRE_DIV-1)
  #define _CLK_PLLR_DIV_MASK (CLK_PLLR_DIV-1)
  #define _CLK_PLL_MUL_MASK (CLK_PLL_MUL)
#endif
//------------------------------------------------------------
#if (CLK_SYS_SOURCE == 0) // HSI
  #define CLK_OSC_SOURCE (CLK_HSI)

  #if   CLK_HSI_PRE_DIV == 1
    #define _CLK_HSI_PRE_DIV_MASK 0
  #elif CLK_HSI_PRE_DIV == 2
    #define _CLK_HSI_PRE_DIV_MASK 1
  #elif CLK_HSI_PRE_DIV == 4
    #define _CLK_HSI_PRE_DIV_MASK 2
  #elif CLK_HSI_PRE_DIV == 8
    #define _CLK_HSI_PRE_DIV_MASK 3
  #elif CLK_HSI_PRE_DIV == 16
    #define _CLK_HSI_PRE_DIV_MASK 4
  #elif CLK_HSI_PRE_DIV == 32
    #define _CLK_HSI_PRE_DIV_MASK 5
  #elif CLK_HSI_PRE_DIV == 64
    #define _CLK_HSI_PRE_DIV_MASK 6
  #elif CLK_HSI_PRE_DIV == 128
    #define _CLK_HSI_PRE_DIV_MASK 7
  #else
    #error "CLK_AHB_APB_DIV is out of range"
  #endif

  #define CLK_SYS_FREQ (CLK_HSI_FREQ/CLK_HSI_PRE_DIV)
  #define _CLK_SYS_SOURCE_MASK 0
#endif
//------------------------------------------------------------
#if (CLK_SYS_SOURCE == 1) // HSE
  #define  CLK_OSC_SOURCE (CLK_HSE)
  #define CLK_SYS_FREQ (CLK_HSE_FREQ)
  #define _CLK_SYS_SOURCE_MASK 1
#endif
//------------------------------------------------------------
#if   CLK_AHB_DIV == 1
  #define _CLK_AHB_DIV_MASK 0
#elif CLK_AHB_DIV == 2
  #define _CLK_AHB_DIV_MASK 8
#elif CLK_AHB_DIV == 4
  #define _CLK_AHB_DIV_MASK 9
#elif CLK_AHB_DIV == 8
  #define _CLK_AHB_DIV_MASK 10
#elif CLK_AHB_DIV == 16
  #define _CLK_AHB_DIV_MASK 11
#elif CLK_AHB_DIV == 64
  #define _CLK_AHB_DIV_MASK 12
#elif CLK_AHB_DIV == 128
  #define _CLK_AHB_DIV_MASK 13
#elif CLK_AHB_DIV == 256
  #define _CLK_AHB_DIV_MASK 14
#elif CLK_AHB_DIV == 512
  #define _CLK_AHB_DIV_MASK 15
#else
  #error "CLK_AHB_DIV is out of range"
#endif
//------------------------------------------------------------
#if   CLK_APB_DIV == 1
  #define _CLK_APB_DIV_MASK 0
#elif CLK_APB_DIV == 2
  #define _CLK_APB_DIV_MASK 4
#elif CLK_APB_DIV == 4
  #define _CLK_APB_DIV_MASK 5
#elif CLK_APB_DIV == 8
  #define _CLK_APB_DIV_MASK 6
#elif CLK_APB_DIV == 16
  #define _CLK_APB_DIV_MASK 7
#else
  #error "CLK_APB_DIV is out of range"
#endif

#if CLK_APB_DIV == 1
  #define _CLK_APB_TIM_X 1
#else
  #define _CLK_APB_TIM_X 2
#endif
//-------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define CLK_AHB_FREQ (CLK_SYS_FREQ/CLK_AHB_DIV)
#define CLK_APB_FREQ (CLK_AHB_FREQ/CLK_APB_DIV)
#define F_CPU (CLK_AHB_FREQ)
#define F_AHB (CLK_AHB_FREQ)
#define F_APB (CLK_APB_FREQ)
#define F_TIM (F_APB *_CLK_APB_TIM_X)
//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
#if F_CPU <= 24000000
  #define _CLK_WAIT_STATE 0
#elif (F_CPU > 24000000) && (F_CPU <= 48000000)
  #define _CLK_WAIT_STATE 1
#elif (F_CPU > 48000000) && (F_CPU <= 64000000)
  #define _CLK_WAIT_STATE 2
#else // > 64Mhz
  #define _CLK_WAIT_STATE 2
  #if !defined(CLK_OVERCLOCKING_EN)
    #error "F_CPU Too high!"
  #endif
#endif
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_CLK_DRV_G0
//---------------------------------------------------------------------------
