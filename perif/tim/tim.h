//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_TIM_H
#define _HK_TIM_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
typedef struct {
  __IO uint32_t* capt_r;
  __IO uint32_t* capt_f;
  uint32_t int_mask_rise;
  uint32_t int_mask_fall;
} tim_capt_t;

void tim_clk_en(TIM_TypeDef* tim);
void tim_irq_en(TIM_TypeDef* tim);
uint8_t tim_check_capt_rise(TIM_TypeDef* tim, tim_capt_t* capt);
uint8_t tim_check_capt_fall(TIM_TypeDef* tim, tim_capt_t* capt);
void tim_clr_capt_rise(TIM_TypeDef* tim, tim_capt_t* capt);
void tim_clr_capt_fall(TIM_TypeDef* tim, tim_capt_t* capt);
void tim_setup_capt(TIM_TypeDef* tim, tim_capt_t* capt, uint8_t chn, uint8_t rising_en, uint8_t falling_en);
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_UART_H







