//------------------------------------------------------------------------------------------
#include "system.h"
#include "pins.h"
#include "tim.h"
#include "rc5_cfg.h"
#include "rc5.h"
//------------------------------------------------------------------------------------------

TIM_TypeDef* rc5_tim;
tim_capt_t rc5_capt;

fpptr rc5_press_handler;
fpptr rc5_hold_handler;

uint16_t rc5_shift;
uint16_t rc5_cod;
uint16_t rc5_key;

uint8_t rc5_cnt;
uint8_t rc5_ev;
uint8_t rc5_hold_prev;
uint8_t rc5_skip_cnt;


#define RC5_BIT_PERIOD (2220)
#define RC5_TIMEOUT (RC5_BIT_PERIOD+100)
#define RC5_HBIT_PERIOD (1140+20)
#define RC5_CODE_LEN 14

void rc5_reset(void)
{
  rc5_tim->CR1 = 0;
  rc5_tim->DIER &= ~TIM_DIER_UIE;

  if (rc5_cnt == RC5_CODE_LEN)
  {
    rc5_cod = rc5_shift;
    st_set_event(rc5_ev,rc5_cod);
  }

  rc5_shift = 0;
  rc5_tim->CNT = 1;
  rc5_shift = 0;
  rc5_cnt = 0;
}

void rc5_int_handler(void)
{
  uint16_t capt;

  if (tim_check_capt_fall(rc5_tim, &rc5_capt))
  {
    if (rc5_cnt == 0)
    {
      rc5_tim->CNT = 1;
      rc5_tim->CR1 = TIM_CR1_CEN;
      rc5_tim->DIER |= TIM_DIER_UIE;

      rc5_shift = 1;
      rc5_cnt++;

#ifdef RC5_LED_PORT
      pin_set(RC5_LED_PORT, RC5_LED_PIN);
#endif
    } else
    {
      capt = rc5_capt.capt_f[0];

      if (capt > RC5_HBIT_PERIOD)
      {
        rc5_tim->CNT = 1;
        rc5_shift <<= 1;
        rc5_shift |= 1;
        rc5_cnt++;
      }
    }

    tim_clr_capt_fall(rc5_tim, &rc5_capt);
  }

  if (tim_check_capt_rise(rc5_tim, &rc5_capt))
  {
      capt = rc5_capt.capt_r[0];

      if (capt > RC5_HBIT_PERIOD)
      {
        rc5_tim->CNT = 1;
        rc5_shift <<= 1;
        rc5_cnt++;
      }

    tim_clr_capt_rise(rc5_tim, &rc5_capt);
  }

  if (rc5_tim->SR & TIM_SR_UIF)
  {
    rc5_tim->SR &= ~TIM_SR_UIF;

    rc5_reset();

#ifdef RC5_LED_PORT
      pin_clr(RC5_LED_PORT, RC5_LED_PIN);
#endif
    
  }
}

void rc5_handler(uint32_t tag)
{
  uint8_t hold;
  uint8_t hold_prev;

  hold = (tag >> 11) & 1;
  rc5_key =  (tag & 63);

  hold_prev = rc5_hold_prev;
  rc5_hold_prev = hold;

  if ((hold ^ hold_prev) == 0)
  {
    if (rc5_skip_cnt < RC5_SKIP_CONST) rc5_skip_cnt++;

    if (rc5_skip_cnt == RC5_SKIP_CONST)
    {
      if (rc5_hold_handler) rc5_hold_handler(rc5_key);
    }

  } else
  {
    rc5_skip_cnt = 0;

    if (rc5_press_handler) rc5_press_handler(rc5_key);
  }
}

uint16_t rc5_get_code(void)
{
  return rc5_cod;
}

uint16_t rc5_get_key(void)
{
  return rc5_key;
}

void rc5_init(TIM_TypeDef* tim, uint8_t chn, fpptr press_h, fpptr hold_h)
{
  int32_t temp;

  rc5_press_handler = press_h;
  rc5_hold_handler = hold_h;

  rc5_tim = tim;

  tim_clk_en(rc5_tim);

  temp = (F_CPU/1000000) - 1;
  if (temp < 0) temp = 0;
  rc5_tim->PSC = temp;
  rc5_tim->CNT = 1;
  rc5_tim->ARR = RC5_TIMEOUT;

  tim_irq_en(rc5_tim);
  tim_setup_capt(rc5_tim, &rc5_capt, chn, 1, 1);
  rc5_tim->CR1 = 0;

  rc5_ev = st_add_task(rc5_handler, SYS_STF_EVENT);
}
//------------------------------------------------------------------------------------------



