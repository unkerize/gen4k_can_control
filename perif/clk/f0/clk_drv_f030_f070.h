//---------------------------------------------------------------------------
#ifndef _HKSYS_CLK_DRV_F030_F070H
#define _HKSYS_CLK_DRV_F030_F070H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define CLK_HSI_FREQ (8*MHZ)

#if defined (STM32F030x6) || defined (STM32F030x8)
#else
 #define CLK_HSI_USE_PREDIV
#endif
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

// CLK_SYS_AHB_DIV
#ifndef CLK_SYS_AHB_DIV
  #error "CLK_SYS_AHB_DIV undefined"
#endif

// CLK_AHB_APB_DIV
#ifndef CLK_AHB_APB_DIV
  #error "CLK_AHB_APB_DIV undefined"
#endif

#if (CLK_SYS_SOURCE == 1) || ( (CLK_SYS_SOURCE == 2) && (CLK_PLL_SOURCE == 1) )
  #ifndef CLK_HSE_FREQ
    #error "CLK_HSE_FREQ undefined"
  #endif

  #if (CLK_HSE_FREQ < (4*MHZ) ) || (CLK_HSE_FREQ > (32*MHZ) )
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

  #if (CLK_PLL_MUL < 2) || (CLK_PLL_MUL > 16)
    #error "CLK_PLL_MUL is out of range"
  #endif

  #ifndef CLK_PRE_DIV
    #error "CLK_PRE_DIV undefined"
  #endif

  #if (CLK_PRE_DIV < 1) || (CLK_PRE_DIV > 16)
    #error "CLK_PRE_DIV is out of range"
  #endif

  #if (CLK_PLL_SOURCE == 0) // HSI
    #define  CLK_OSC_SOURCE (CLK_HSI)

    #ifndef CLK_HSI_USE_PREDIV
      #define CLK_OSC_FREQ (CLK_HSI_FREQ/2)
      #define _PLL_OSC_MASK 0
    #else
      #define CLK_OSC_FREQ (CLK_HSI_FREQ/CLK_PRE_DIV)
      #define _CLK_USE_PREDIV
      #define _PLL_OSC_MASK 1
    #endif
  #endif

  #if (CLK_PLL_SOURCE == 1) // HSE
    #define CLK_OSC_SOURCE (CLK_HSE)
    #define CLK_OSC_FREQ (CLK_HSE_FREQ/CLK_PRE_DIV)
    #define _CLK_USE_PREDIV
    #define _PLL_OSC_MASK 2
  #endif

  #define CLK_SYS_FREQ (CLK_OSC_FREQ*CLK_PLL_MUL)

  #if (CLK_SYS_FREQ < 16*MHZ)
    #error "PLL output should be 16..48 MHz"
  #endif

  #if !defined(CLK_OVERCLOCKING_EN) && (CLK_SYS_FREQ > 48*MHZ)
    #error "PLL output should be 16..48 MHz"
  #endif

  #define _CLK_SYS_SOURCE_MASK 2
#endif

#if (CLK_SYS_SOURCE == 0) // HSI
  #define CLK_OSC_SOURCE (CLK_HSI)
  #define CLK_SYS_FREQ (CLK_HSI_FREQ)
  #define _CLK_SYS_SOURCE_MASK 0
#endif

#if (CLK_SYS_SOURCE == 1) // HSE
  #define  CLK_OSC_SOURCE (CLK_HSE)
  #define CLK_SYS_FREQ (CLK_HSE_FREQ)
  #define _CLK_SYS_SOURCE_MASK 1
#endif
//------------------------------------------------------------
#define _CLK_PREDIV_MASK (CLK_PRE_DIV-1)
#define _CLK_PLL_MASK (CLK_PLL_MUL-2)

#if   CLK_SYS_AHB_DIV == 1
  #define _CLK_AHB_DIV_MASK 0
#elif CLK_SYS_AHB_DIV == 2
  #define _CLK_AHB_DIV_MASK 8
#elif CLK_SYS_AHB_DIV == 4
  #define _CLK_AHB_DIV_MASK 9
#elif CLK_SYS_AHB_DIV == 8
  #define _CLK_AHB_DIV_MASK 10
#elif CLK_SYS_AHB_DIV == 16
  #define _CLK_AHB_DIV_MASK 11
#elif CLK_SYS_AHB_DIV == 64
  #define _CLK_AHB_DIV_MASK 12
#elif CLK_SYS_AHB_DIV == 128
  #define _CLK_AHB_DIV_MASK 13
#elif CLK_SYS_AHB_DIV == 256
  #define _CLK_AHB_DIV_MASK 14
#elif CLK_SYS_AHB_DIV == 512
  #define _CLK_AHB_DIV_MASK 15
#else
  #error "CLK_SYS_AHB_DIV is out of range"
#endif
//------------------------------------------------------------
#if   CLK_AHB_APB_DIV == 1
  #define _CLK_APB_DIV_MASK 0
#elif CLK_AHB_APB_DIV == 2
  #define _CLK_APB_DIV_MASK 4
#elif CLK_AHB_APB_DIV == 4
  #define _CLK_APB_DIV_MASK 5
#elif CLK_AHB_APB_DIV == 8
  #define _CLK_APB_DIV_MASK 6
#elif CLK_AHB_APB_DIV == 16
  #define _CLK_APB_DIV_MASK 7
#else
  #error "CLK_AHB_APB_DIV is out of range"
#endif

#if CLK_AHB_APB_DIV == 1
  #define _CLK_APB_TIM_X 1
#else
  #define _CLK_APB_TIM_X 2
#endif
//-------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define CLK_AHB_FREQ (CLK_SYS_FREQ/CLK_SYS_AHB_DIV)
#define CLK_APB_FREQ (CLK_AHB_FREQ /CLK_AHB_APB_DIV)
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
#elif F_CPU > 48000000
  #define _CLK_WAIT_STATE 1

  #if !defined(CLK_OVERCLOCKING_EN)
    #error "F_CPU Too high!"
  #endif
#endif
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _HKSYS_CLK_DRV_F030_F070H
//---------------------------------------------------------------------------
