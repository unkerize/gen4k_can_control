#ifndef _HKSYS_CFG_G4
#define _HKSYS_CFG_G4

#ifdef __cplusplus
 extern "C" {
#endif
//-----------------------------------------------------------------------------
// clk options
// HSI_FREQ=16Mhz

// CLK_SOURCE: CLK_HSI[0], CLK_HSE[1], CLK_PLL[2]
//#define CLK_SYS_SOURCE CLK_HSI //CLK_PLL
#define CLK_SYS_SOURCE CLK_PLL

// PLL_SOURCE: CLK_HSI[0], CLK_HSE[1]
#define CLK_PLL_SOURCE CLK_HSI
//8..127
#define CLK_PLL_MUL 18//20//16//16//42//43 || -> 144MHz -> for CAN
// 1..16
#define CLK_PLL_PRE_DIV 1
// 2, 4, 6, 8
#define CLK_PLLR_DIV 2
// 1, 2, 4..512
#define CLK_AHB_DIV 1
// 1, 2, 4, 8, 16
#define CLK_APB1_DIV 1
// 1, 2, 4, 8, 16
#define CLK_APB2_DIV 1

#define CLK_HSE_FREQ 8000000 // Hz
//--------------------------------
// if defined  -> then used[on], if not ->[off]
// 2..31
#define CLK_PLLP_DIV 6
// if defined  -> then used[on], if not ->[off]
//  2, 4, 6, 8
#define CLK_PLLQ_DIV 2

//--------------------------------
// enables overclocking
//#define CLK_OVERCLOCKING_EN
//-----------------------------------------------------------------------------
// Remap options
//#define REMAP_PA11 // PA11->>PA9
//#define REMAP_PA12 // PA12->>PA10
//-----------------------------------------------------------------------------
// FLASH options
#define FLASH_PAGE_SIZE 2048
// STM32G431xB: PAGE_NUM=64
// STM32G431x8: PAGE_NUM=32
#define FLASH_PAGE_NUM 64
//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_CFG_G4

