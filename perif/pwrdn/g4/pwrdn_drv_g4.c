//---------------------------------------------------------------------------
// RTC
#include "system.h"
#include "pwrdn.h"
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void pwrdn_set(uint8_t pwrdn_mode) //sleep_mode: 0-stop_0, 1-standby
{
  if (pwrdn_mode == PWRDN_SLEEP) SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
  else SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;

  if (pwrdn_mode == PWRDN_SLEEP) return;

  PWR->CR1 &= ~PWR_CR1_LPMS_Msk;

  if (pwrdn_mode == PWRDN_STOP_0) return;

  if (pwrdn_mode == PWRDN_STOP_1)
  {
    PWR->CR1 |= 1 << PWR_CR1_LPMS_Pos;
    return;
  }

  if (pwrdn_mode == PWRDN_STANDBY)
  {
    PWR->CR1 |= 3 << PWR_CR1_LPMS_Pos;
  }
}

void pwrdn_entry(void)
{
  __WFI();
}

void pwrdn_init(void)
{
  RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;

  SCB->SCR &= ~SCB_SCR_SLEEPONEXIT_Msk;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
