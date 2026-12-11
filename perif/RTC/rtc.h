//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_RTC_H
#define _HK_RTC_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
#include "rtc_drv.h"
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define RTC_CLK_LSI 0
#define RTC_CLK_LSE 1

#define RTC_CALIB_FREQ_512HZ 0
#define RTC_CALIB_FREQ_1HZ   1


#pragma pack(push,1)
typedef struct {
  uint8_t sec;
  uint8_t min;
  uint8_t hour;
  uint8_t day;
  uint8_t weekday;
  uint8_t month;
  uint8_t year;
} time_t;
#pragma pack(pop)

#ifdef RTC_WAKEUP_TIMER
void rtc_wakeup_tim_set(uint8_t en, uint16_t div, fptr wu_handler);
#endif

#ifdef RTC_CALIB_OUT
void rtc_calib_out_set(uint8_t en, uint8_t freq); // en:0/1, freq:0-512Hz, 1-1Hz
#endif

void rtc_set_time(time_t* tim);
void rtc_get_time(time_t* tim);
void rtc_alarm_set(uint8_t en, time_t* alrm, fptr alrm_handler);

// clk: 0-LSI, 1-LSE
// pre_async, pre_sync: if any=0 -> default(1Hz)
void rtc_init(uint8_t clk, uint16_t pre_async, uint16_t pre_sync);

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_RTC_H


