//-------------------------------------------------------------------------
#include "system.h"
#include "clk.h"
//-------------------------------------------------------------------------
void clk_init(void)
{
  FLASH->ACR |= FLASH_ACR_PRFTBE;

#if _CLK_WAIT_STATE != 0
  FLASH->ACR |= 1<<FLASH_ACR_LATENCY_Pos;
#endif

#ifdef _CLK_USE_PREDIV
  RCC->CFGR2 = (uint32_t) _CLK_PREDIV_MASK;
#endif

#if CLK_OSC_SOURCE == 1 // HSE
  RCC->CR |= RCC_CR_HSEON;

  while ((RCC->CR & RCC_CR_HSERDY) != RCC_CR_HSERDY) {}; // wait for stable
#endif

#if CLK_SYS_SOURCE == 2
  RCC->CFGR |= (_CLK_PLL_MASK<<RCC_CFGR_PLLMUL_Pos)  | (_PLL_OSC_MASK<<15);

  RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) != RCC_CR_PLLRDY) {};  // wait for stable
#endif

  RCC->CFGR |= (_CLK_AHB_DIV_MASK<<RCC_CFGR_HPRE_Pos)  | (_CLK_APB_DIV_MASK<<RCC_CFGR_PPRE_Pos)  ;

  RCC->CFGR |= _CLK_SYS_SOURCE_MASK<<RCC_CFGR_SW_Pos;
}
//---------------------------------------------------------------------------
