#ifndef _HKSYS_CFG_F030
#define _HKSYS_CFG_F030

#ifdef __cplusplus
 extern "C" {
#endif
//-----------------------------------------------------------------------------
// clk options
// HSI->SYS->
// HSE->SYS->
// PLL->SYS->
//
//  HSI->[/2 <> /PRE_DIV]->PLL_MUL->SYS->
//  HSE->[      /PRE_DIV]->PLL_MUL->SYS->
//   ->SYS->SYS_AHB_DIV->AHB->AHB_APB_DIV->APB

// CLK_SOURCE: CLK_HSI[0], CLK_HSE[1], CLK_PLL[2]
#define CLK_SYS_SOURCE CLK_HSI

// PLL_SOURCE: CLK_HSI[0], CLK_HSE[1]
#define CLK_PLL_SOURCE CLK_HSI
//2..16
#define CLK_PLL_MUL 12
// 1..16
#define CLK_PRE_DIV 1
// 1, 2, 4..512
#define CLK_SYS_AHB_DIV 1
// 1, 2, 4, 8, 16
#define CLK_AHB_APB_DIV 1

#define CLK_HSE_FREQ 8000000 // Hz

//#define CLK_OVERCLOCKING_EN // en_overclocking
//-----------------------------------------------------------------------------
// Remap options
#define REMAP_DMA_ADC 0          // 0: CHAN_1, 1:CHAN_2
#define REMAP_DMA_USART1_TX 1    // 0: CHAN_2, 1:CHAN_4
#define REMAP_DMA_USART1_RX 1    // 0: CHAN_3, 1:CHAN_5
//-----------------------------------------------------------------------------
// FLASH options
// F030F4
#define FLASH_PAGE_SIZE 1024
#define FLASH_PAGE_NUM 16
//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_CFG_F030

