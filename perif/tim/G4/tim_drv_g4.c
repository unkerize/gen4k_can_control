//---------------------------------------------------------------------------
#include "system.h"
#include "tim.h"

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#define TIM_DRV_CAPT_FILTER 0x07

void tim_clk_en(TIM_TypeDef* tim)
{
  if (tim == TIM1) {RCC->APB2ENR |= RCC_APB2ENR_TIM1EN; return;}
  if (tim == TIM2) {RCC->APB1ENR1 |= RCC_APB1ENR1_TIM2EN; return;}
  if (tim == TIM3) {RCC->APB1ENR1 |= RCC_APB1ENR1_TIM3EN; return;}
  if (tim == TIM4) {RCC->APB1ENR1 |= RCC_APB1ENR1_TIM4EN; return;}
  if (tim == TIM6) {RCC->APB1ENR1 |= RCC_APB1ENR1_TIM6EN; return;}
  if (tim == TIM7) {RCC->APB1ENR1 |= RCC_APB1ENR1_TIM7EN; return;}
  if (tim == TIM8) {RCC->APB2ENR |= RCC_APB2ENR_TIM8EN; return;}
  if (tim == TIM15) {RCC->APB2ENR |= RCC_APB2ENR_TIM15EN; return;}
  if (tim == TIM16) {RCC->APB2ENR |= RCC_APB2ENR_TIM16EN; return;}
  if (tim == TIM17) {RCC->APB2ENR |= RCC_APB2ENR_TIM17EN; return;}

#ifdef RCC_APB1ENR1_TIM5EN
  if (tim == TIM5) {RCC->APB1ENR1 |= RCC_APB1ENR1_TIM5EN; return;}
#endif

#ifdef RCC_APB2ENR_TIM20EN
  if (tim == TIM20) RCC->APB2ENR |= RCC_APB2ENR_TIM20EN;
#endif
}


void tim_irq_en(TIM_TypeDef* tim)
{
  if (tim == TIM1)
  {
    NVIC_EnableIRQ(TIM1_BRK_TIM15_IRQn);
    NVIC_EnableIRQ(TIM1_UP_TIM16_IRQn);
    NVIC_EnableIRQ(TIM1_TRG_COM_TIM17_IRQn);
    NVIC_EnableIRQ(TIM1_CC_IRQn);
    return;
  }

  if (tim == TIM2) {NVIC_EnableIRQ(TIM2_IRQn); return;}
  if (tim == TIM3) {NVIC_EnableIRQ(TIM3_IRQn); return;}
  if (tim == TIM4) {NVIC_EnableIRQ(TIM4_IRQn); return;}

  if (tim == TIM6) {NVIC_EnableIRQ(TIM6_DAC_IRQn); return;}

#if defined (STM32G431xx) || defined (STM32G441xx) || defined (STM32G471xx) || defined (STM32G491xx) || defined (STM32G4A1xx)
  if (tim == TIM7) {NVIC_EnableIRQ(TIM7_IRQn); return;}
#else
  if (tim == TIM7) {NVIC_EnableIRQ(TIM6_DAC_IRQn); return;}
#endif

  if (tim == TIM8)
  {
    NVIC_EnableIRQ(TIM8_BRK_IRQn);
    NVIC_EnableIRQ(TIM8_UP_IRQn);
    NVIC_EnableIRQ(TIM8_TRG_COM_IRQn);
    NVIC_EnableIRQ(TIM8_CC_IRQn);
    return;
  }

  if (tim == TIM15) {NVIC_EnableIRQ(TIM1_BRK_TIM15_IRQn); return;}
  if (tim == TIM16) {NVIC_EnableIRQ(TIM1_UP_TIM16_IRQn); return;}
  if (tim == TIM17) {NVIC_EnableIRQ(TIM1_TRG_COM_TIM17_IRQn); return;}

#ifdef RCC_APB1ENR1_TIM5EN
  if (tim == TIM5) {NVIC_EnableIRQ(TIM5_IRQn); return;}
#endif

#ifdef RCC_APB2ENR_TIM20EN
  if (tim == TIM20)
  {
    NVIC_EnableIRQ(TIM20_BRK_IRQn);
    NVIC_EnableIRQ(TIM20_UP_IRQn);
    NVIC_EnableIRQ(TIM20_TRG_COM_IRQn);
    NVIC_EnableIRQ(TIM20_CC_IRQn);
  }
#endif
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

//---------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif // __cplusplus
//---------------------------------------------------------------------------

