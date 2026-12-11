//---------------------------------------------------------------------------
#include "system.h"
#include "tim.h"
//---------------------------------------------------------------------------
#define TIM_DRV_CAPT_FILTER 0x07
//---------------------------------------------------------------------------

void tim_clk_en(TIM_TypeDef* tim)
{
  if (tim == TIM1)  {RCC->APBENR2  |= RCC_APBENR2_TIM1EN; return;}
  if (tim == TIM3)  {RCC->APBENR1  |= RCC_APBENR1_TIM3EN ; return;}
  if (tim == TIM14) {RCC->APBENR2  |= RCC_APBENR2_TIM14EN ; return;}
  if (tim == TIM16) {RCC->APBENR2  |= RCC_APBENR2_TIM16EN ; return;}
  if (tim == TIM17) {RCC->APBENR2  |= RCC_APBENR2_TIM17EN ; return;}
}

//---------------------------------------------------------------------------
void tim_irq_en(TIM_TypeDef* tim)
{
  if (tim == TIM1)
  {
    NVIC_EnableIRQ(TIM1_BRK_UP_TRG_COM_IRQn);
    NVIC_EnableIRQ(TIM1_CC_IRQn);
    return;
  }

  if (tim == TIM3) {NVIC_EnableIRQ(TIM3_IRQn); return;}

  if (tim == TIM14) {NVIC_EnableIRQ(TIM14_IRQn); return;}
  if (tim == TIM16) {NVIC_EnableIRQ(TIM16_IRQn); return;}
  if (tim == TIM17) {NVIC_EnableIRQ(TIM17_IRQn); return;}
}

uint8_t tim_check_capt_rise(TIM_TypeDef* tim, tim_capt_t* capt)
{
  return (tim->SR & capt->int_mask_rise) != 0;
}

uint8_t tim_check_capt_fall(TIM_TypeDef* tim, tim_capt_t* capt)
{
  return (tim->SR & capt->int_mask_fall) != 0;
}

void tim_clr_capt_rise(TIM_TypeDef* tim, tim_capt_t* capt)
{
  tim->SR &= ~capt->int_mask_rise;
}

void tim_clr_capt_fall(TIM_TypeDef* tim, tim_capt_t* capt)
{
  tim->SR &= ~capt->int_mask_fall;
}

void tim_setup_capt(TIM_TypeDef* tim, tim_capt_t* capt, uint8_t chn, uint8_t rising_en, uint8_t falling_en)
{
  if (chn == 0)
  {
    tim->CCMR1 = ( (TIM_CCMR1_CC1S_0 * 1 | TIM_CCMR1_IC1F_0*TIM_DRV_CAPT_FILTER )*rising_en) | ( (TIM_CCMR1_CC2S_0 * 2 | TIM_CCMR1_IC2F_0*TIM_DRV_CAPT_FILTER )*falling_en);
    capt->capt_r = &tim->CCR1;
    capt->capt_f = &tim->CCR2;
    tim->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC2P;

    if (rising_en) tim->DIER |= TIM_DIER_CC1IE;
    if (falling_en) tim->DIER |= TIM_DIER_CC2IE;

    capt->int_mask_rise = TIM_DIER_CC1IE;
    capt->int_mask_fall = TIM_DIER_CC2IE;
  }

  if (chn == 1)
  {
    tim->CCMR1 = ( (TIM_CCMR1_CC1S_0 * 2 | TIM_CCMR1_IC1F_0*TIM_DRV_CAPT_FILTER )*rising_en) | ( (TIM_CCMR1_CC2S_0 * 1 | TIM_CCMR1_IC2F_0*TIM_DRV_CAPT_FILTER )*falling_en);
    capt->capt_r = &tim->CCR1;
    capt->capt_f = &tim->CCR2;
    tim->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E | TIM_CCER_CC2P;
    if (rising_en) tim->DIER |= TIM_DIER_CC1IE;
    if (falling_en) tim->DIER |= TIM_DIER_CC2IE;

    capt->int_mask_rise = TIM_DIER_CC1IE;
    capt->int_mask_fall = TIM_DIER_CC2IE;
  }

  if (chn == 2)
  {
    tim->CCMR2 = ( (TIM_CCMR2_CC3S_0 * 1 | TIM_CCMR2_IC3F_0*TIM_DRV_CAPT_FILTER )*rising_en) | ( (TIM_CCMR2_CC4S_0 * 2 | TIM_CCMR2_IC4F_0*TIM_DRV_CAPT_FILTER )*falling_en);
    capt->capt_r = &tim->CCR3;
    capt->capt_f = &tim->CCR4;
    tim->CCER = TIM_CCER_CC3E | TIM_CCER_CC4E | TIM_CCER_CC4P;
    if (rising_en) tim->DIER |= TIM_DIER_CC3IE;
    if (falling_en) tim->DIER |= TIM_DIER_CC4IE;

    capt->int_mask_rise = TIM_DIER_CC3IE;
    capt->int_mask_fall = TIM_DIER_CC4IE;
  }

  if (chn == 3)
  {
    tim->CCMR2 = ( (TIM_CCMR2_CC3S_0 * 2 | TIM_CCMR2_IC3F_0*TIM_DRV_CAPT_FILTER )*rising_en) | ( (TIM_CCMR2_CC4S_0 * 1 | TIM_CCMR2_IC4F_0*TIM_DRV_CAPT_FILTER )*falling_en);
    capt->capt_r = &tim->CCR3;
    capt->capt_f = &tim->CCR4;
    tim->CCER = TIM_CCER_CC3E | TIM_CCER_CC4E | TIM_CCER_CC4P;
    if (rising_en) tim->DIER |= TIM_DIER_CC3IE;
    if (falling_en) tim->DIER |= TIM_DIER_CC4IE;

    capt->int_mask_rise = TIM_DIER_CC3IE;
    capt->int_mask_fall = TIM_DIER_CC4IE;
  }
}

