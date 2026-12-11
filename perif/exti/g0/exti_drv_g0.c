//-------------------------------------------------------------------------
#include "system.h"
#include "exti.h"
//-------------------------------------------------------------------------
void exti_set_en(uint8_t pin, uint8_t en)
{
  if (en) EXTI->IMR1 |= 1<<pin;
  else EXTI->IMR1 &= ~(1<<pin);
}

void exti_setup(uint8_t port, uint8_t pin, uint8_t cfg)
{
  uint8_t reg;
  uint8_t bits;

  reg = (pin >> 2) & 3;
  bits = pin & 3;

  EXTI->EXTICR[reg] = port << (8 * bits);

  if (cfg & EXTI_CFG_FALLING) EXTI->FTSR1 |= 1<<pin;
  if (cfg & EXTI_CFG_RISING)  EXTI->RTSR1 |= 1<<pin;

  if (cfg & EXTI_CFG_ENABLE) exti_set_en(pin, 1);
  else exti_set_en(pin, 0);
}

void exti_init(void)
{
//  NVIC_SetPriority(EXTI0_1_IRQn,  0x2); // optional
//  NVIC_SetPriority(EXTI2_3_IRQn,  0x2); // optional
//  NVIC_SetPriority(EXTI4_15_IRQn,  0x2); // optional
  NVIC_EnableIRQ(EXTI0_1_IRQn);
  NVIC_EnableIRQ(EXTI2_3_IRQn);
  NVIC_EnableIRQ(EXTI4_15_IRQn);
}

uint8_t exti_check(uint8_t pin)
{
  return (  (EXTI->RPR1 & (1<<pin) ) != 0 ) || (  (EXTI->FPR1 & (1<<pin) ) != 0 );
}


void exti_reset(uint8_t pin)
{
  EXTI->RPR1 = (1<<pin);
  EXTI->FPR1 = (1<<pin);
}

uint8_t exti_check_rise(uint8_t pin)
{
  return (EXTI->RPR1 & (1<<pin) ) != 0;
}

uint8_t exti_check_fall(uint8_t pin)
{
  return (EXTI->FPR1 & (1<<pin) ) != 0;
}

void exti_reset_rise(uint8_t pin)
{
  EXTI->RPR1 = (1<<pin);
}

void exti_reset_fall(uint8_t pin)
{
  EXTI->FPR1 = (1<<pin);
}
//-------------------------------------------------------------------------
