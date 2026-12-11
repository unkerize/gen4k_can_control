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
    PWR->CR1 |= PWR_CR1_LPMS_0*1;
    return;
  }
  
  if (pwrdn_mode == PWRDN_STANDBY)
  {
    PWR->CR1 |= PWR_CR1_LPMS_0*3;
  }
}

void pwrdn_entry(void)
{
  __WFI();
}

void pwrdn_init(void)
{
  RCC->APBENR1 |= RCC_APBENR1_PWREN;
  
  SCB->SCR &= ~SCB_SCR_SLEEPONEXIT_Msk;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
