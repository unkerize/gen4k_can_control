#ifndef _HKSYS_CFG_G030
#define _HKSYS_CFG_G030

#ifdef __cplusplus
 extern "C" {
#endif
//-----------------------------------------------------------------------------
// clk options
// ->SYSCLK->[/CLK_AHB_DIV]->HCLK->[/CLK_APB_DIV]->PCLK
//   HSI->[/CLK_HSI_PRE_DIV]->SYSCLK->
//   HSE ->SYSCLK->
//   PLLR->SYSCLK->
//
//  HSI->[/CLK_PLL_PRE_DIV]->[*CLK_PLL_MUL]->[/CLK_PLLR_DIV]->PLLR->
//  HSE->[/CLK_PLL_PRE_DIV]->[*CLK_PLL_MUL]->[/CLK_PLLR_DIV]->PLLR->

// CLK_SOURCE: CLK_HSI[0], CLK_HSE[1], CLK_PLL[2]
#define CLK_SYS_SOURCE  CLK_HSI
//#define CLK_SYS_SOURCE  CLK_PLL

// PLL_SOURCE: CLK_HSI[0], CLK_HSE[1]
#define CLK_PLL_SOURCE CLK_HSI
//8..86
#define CLK_PLL_MUL 8//16//42//43
// 1, 2, 4, 8, 16, 32, 64, 128
#define CLK_HSI_PRE_DIV 1
// 1..8
#define CLK_PLL_PRE_DIV 1
// 2..8
#define CLK_PLLR_DIV 1
// 1, 2, 4..512
#define CLK_AHB_DIV 1
// 1, 2, 4, 8, 16
#define CLK_APB_DIV 1

#define CLK_HSE_FREQ 8000000 // Hz
//--------------------------------
// if defined  -> then used[on], if not ->[off]
// 2..32
#define CLK_PLLP_DIV 2
// if defined  -> then used[on], if not ->[off]
//  2..8
#define CLK_PLLQ_DIV 2

//--------------------------------
// enables overclocking
//#define CLK_OVERCLOCKING_EN
//-----------------------------------------------------------------------------
// Remap options
#define REMAP_PA11 // PA11->>PA9
#define REMAP_PA12 // PA12->>PA10
//-----------------------------------------------------------------------------
// FLASH options
#define FLASH_PAGE_SIZE 2048
// STM32G030x6: PAGE_NUM=16
// STM32G030x8: PAGE_NUM=32
#define FLASH_PAGE_NUM 16
//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_CFG_G030

