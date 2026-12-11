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

  if (pwrdn_mode == PWRDN_STOP_0)
  {
    PWR->CR &= ~(PWR_CR_LPDS | PWR_CR_PDDS);
    return;
  }

  if (pwrdn_mode == PWRDN_STOP_1)
  {
    PWR->CR &= ~(PWR_CR_PDDS);
    PWR->CR |= (PWR_CR_LPDS);
    return;
  }

  if (pwrdn_mode == PWRDN_STANDBY)
  {
    PWR->CR &= ~(PWR_CR_LPDS);
    PWR->CR |= (PWR_CR_PDDS);
  }
}

void pwrdn_entry(void)
{
  __WFI();
}

void pwrdn_init(void)
{
  RCC->APB1ENR |= RCC_APB1ENR_PWREN;

  SCB->SCR &= ~SCB_SCR_SLEEPONEXIT_Msk;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
