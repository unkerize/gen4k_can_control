//-------------------------------------------------------------------------
#include "system.h"
#include "clk.h"
//-------------------------------------------------------------------------
void clk_init(void)
{
  PWR->CR5 = 0; // core voltage range 1, boost mode (max power)

  FLASH->ACR = FLASH_ACR_ICEN*1 | FLASH_ACR_DCEN*1 | FLASH_ACR_PRFTEN*1 | (_CLK_WAIT_STATE<<FLASH_ACR_LATENCY_Pos) | (1<<18);

#if CLK_OSC_SOURCE == 1 // HSE
  RCC->CR |= RCC_CR_HSEON;

  while ((RCC->CR & RCC_CR_HSERDY) != RCC_CR_HSERDY) {}; // wait for stable
#endif

#if CLK_SYS_SOURCE == 2
   #define _CLK_PLL_Q ( (_CLK_PLLQ_EN<<RCC_PLLCFGR_PLLQEN_Pos) | (_CLK_PLLQ_MASK<<RCC_PLLCFGR_PLLQ_Pos) )

  RCC->PLLCFGR =
    (_PLL_OSC_MASK<<RCC_PLLCFGR_PLLSRC_Pos) |
    (_CLK_PLL_PRE_DIV_MASK<<RCC_PLLCFGR_PLLM_Pos) |
    (_CLK_PLL_MUL_MASK<<RCC_PLLCFGR_PLLN_Pos) |
    (_CLK_PLLP_EN<<RCC_PLLCFGR_PLLPEN_Pos)*1  |
    (_CLK_PLLP_MASK<<RCC_PLLCFGR_PLLPDIV_Pos) |
    RCC_PLLCFGR_PLLREN |
    (_CLK_PLLR_MASK<<RCC_PLLCFGR_PLLR_Pos) |
    _CLK_PLL_Q;

  RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) != RCC_CR_PLLRDY) {};  // wait for stable
#endif

  RCC->CFGR = (_CLK_AHB_MASK<<RCC_CFGR_HPRE_Pos)  | (_CLK_APB1_MASK<<RCC_CFGR_PPRE1_Pos)  |
  (_CLK_APB2_MASK<<RCC_CFGR_PPRE2_Pos) | _CLK_SYS_SOURCE_MASK<<RCC_CFGR_SW_Pos;
}
//---------------------------------------------------------------------------
