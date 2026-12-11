//---------------------------------------------------------------------------
// RTC
#include "system.h"
#include "rtc.h"
//---------------------------------------------------------------------------
fptr rtc_wu_handler;
fptr rtc_alrm_handler;
//---------------------------------------------------------------------------
void RTC_WKUP_IRQHandler(void)
{
  if (RTC->SR & RTC_SR_WUTF)
  {
    RTC->SCR = RTC_SCR_CWUTF;

    EXTI->PR1 |= EXTI_IMR1_IM20;

    if (rtc_wu_handler) rtc_wu_handler();
  }
}

void RTC_Alarm_IRQHandler(void)
{
  if (RTC->SR & RTC_SR_ALRAF)
  {
    RTC->SCR = RTC_SCR_CALRAF;
    if (rtc_alrm_handler) rtc_alrm_handler();
  }
}

void rtc_calib_out_set(uint8_t en, uint8_t freq)
{
  uint8_t freq_factor;

  if (freq == RTC_CALIB_FREQ_512HZ) freq_factor = 0;
  if (freq == RTC_CALIB_FREQ_1HZ  ) freq_factor = 1;

  RTC->ICSR |= RTC_ICSR_INIT;
  while ((RTC->ICSR & RTC_ICSR_INITF) == 0) {}

  if (en == 0)
  {
    RTC->CR &= ~(RTC_CR_COE | RTC_CR_COSEL);
  } else
  {
    RTC->CR &= ~RTC_CR_COSEL;
    RTC->CR |= (RTC_CR_COE | RTC_CR_COSEL*freq_factor);
  }

  RTC->ICSR &= ~RTC_ICSR_INIT;
}

void rtc_wakeup_tim_set(uint8_t en, uint16_t period, fptr wu_handler) // period:ms[32000 max]
{
  uint32_t div;

  rtc_wu_handler = wu_handler;

  RTC->CR &= ~(RTC_CR_WUTE | RTC_CR_WUTIE);

  while ((RTC->ICSR & RTC_ICSR_WUTWF) == 0) {}

  if (en == 0) return;

  if (period > 32000) period = 32000;

//  div = period<ms>*32768/(16*1000)
  div = period*32768/16/1000;

  RTC->WUTR = div;

  EXTI->IMR1 |= EXTI_IMR1_IM20;
  EXTI->RTSR1 |= EXTI_IMR1_IM20;

  RTC->CR |= RTC_CR_WUTE | RTC_CR_WUTIE;

  NVIC_EnableIRQ(RTC_WKUP_IRQn);
}

void rtc_set_time(time_t* tim)
{
  uint32_t tr;

  RTC->ICSR |= RTC_ICSR_INIT;
  while ((RTC->ICSR & RTC_ICSR_INITF) == 0) {};

  tr  = (tim->sec % 10) | ((tim->sec / 10) << 4);
  tr |= ((tim->min % 10) << 8) | ((tim->min / 10) << 12);
  tr |= ((tim->hour % 10) << 16) | ((tim->hour / 10) << 20);

  RTC->TR = tr;

  tr  = (tim->day % 10) | ((tim->day / 10) << 4);
  tr |= ((tim->month % 10) << 8) | ((tim->month / 10) << 12);
  tr |= ((tim->weekday << 13));
  tr |= ((tim->year % 10) << 16) | ((tim->year / 10) << 20);

  RTC->DR = tr;

  RTC->ICSR &= ~RTC_ICSR_INIT;
}


void rtc_get_time(time_t* tim)
{
  uint32_t tr;
  uint32_t dr;

  tr = RTC->TR;
  dr = RTC->DR;

  tim->sec = (tr & 0xf) + ((tr >> 4) & 0x7) * 10 ;
  tim->min = ((tr >> 8) & 0xf) + ((tr >> 12) & 0x7)*10;
  tim->hour = ((tr >> 16) & 0xf) + ((tr >> 20) & 0x3)*10;

  tim->day = ((dr >> 0) & 0xf) + ((dr >> 4) & 0x3)*10;
  tim->month = ((dr >> 8) & 0xf) + ((dr >> 12) & 0x1)*10;
  tim->weekday = ((dr >> 13) & 0x7);
  tim->year = ((dr >> 16) & 0xf) + ((dr >> 20) & 0xf)*10;
}


void rtc_alarm_set(uint8_t en, time_t* alrm, fptr alrm_handler)
{
  uint32_t tr;

  rtc_alrm_handler = alrm_handler;

  RTC->CR &= ~(RTC_CR_ALRAE | RTC_CR_ALRAIE);

  while ((RTC->ICSR & RTC_ICSR_ALRAWF) == 0) {}

  if (en == 0) return;

  tr  = (alrm->sec % 10) | ((alrm->sec / 10) << 4);
  tr |= ((alrm->min % 10) << 8) | ((alrm->min / 10) << 12);
  tr |= ((alrm->hour % 10) << 16) | ((alrm->hour / 10) << 20);
  tr |= ((alrm->day % 10) << 24) | ((alrm->day / 10) << 28);

  RTC->ALRMAR = tr;

  RTC->CR |= RTC_CR_ALRAE | RTC_CR_ALRAIE;

  NVIC_EnableIRQ(RTC_Alarm_IRQn);
}


// clk: 0-LSI, 1-LSE
// pre_async, pre_sync: if any=0 -> default(1Hz)
void rtc_init(uint8_t clk, uint16_t pre_async, uint16_t pre_sync)
{
  RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN | RCC_APB1ENR1_RTCAPBEN;

  PWR->CR1 |= PWR_CR1_DBP; //RTC write enable

  RCC->BDCR = RCC_BDCR_BDRST; //RTC reset
  RCC->BDCR &= ~RCC_BDCR_BDRST;

  if (clk == RTC_CLK_LSI)
  {
    RCC->CSR |= RCC_CSR_LSION;

    while ( (RCC->CSR & RCC_CSR_LSIRDY) == 0);

    RCC->BDCR = RCC_BDCR_RTCSEL_0*2 | RCC_BDCR_RTCEN;
  }

  if (clk == RTC_CLK_LSE )
  {
    RCC->BDCR = RCC_BDCR_LSEON | RCC_BDCR_LSEDRV_0*3;

    while ( (RCC->BDCR & RCC_BDCR_LSERDY) == 0);

    RCC->BDCR |= RCC_BDCR_RTCSEL_0*1 | RCC_BDCR_RTCEN;
  }

  RTC->WPR = 0xCA;
  RTC->WPR = 0x53;

  RTC->ICSR |= RTC_ICSR_INIT;
  while ((RTC->ICSR & RTC_ICSR_INITF) == 0) {}

  if ( (pre_async != 0) && (pre_sync != 0) )
  {
    RTC->PRER = (pre_async << 16) | pre_sync;
//    RTC->PRER = (0x7F << 16) | 246; ////(0xFF-100);
  }

  RTC->TR = 0;
  RTC->DR = 0;

  RTC->ICSR &= ~RTC_ICSR_INIT;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
