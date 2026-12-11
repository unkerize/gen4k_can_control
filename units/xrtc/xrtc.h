//-----------------------------------------------------------------------------
#ifndef _HK_XRTC_H
#define _HK_XRTC_H

#ifdef __cplusplus
 extern "C" {
#endif
//-----------------------------------------------------------------------------
#include "system.h"
//-----------------------------------------------------------------------------
#define XRTC_SET_CLOCK_RUN   1
#define XRTC_SET_CLOCK_SEC   2
#define XRTC_SET_CLOCK_MIN   3
#define XRTC_SET_CLOCK_HOUR  4
#define XRTC_SET_CLOCK_DAY   5
#define XRTC_SET_CLOCK_DATE  6
#define XRTC_SET_CLOCK_MONTH 7
#define XRTC_SET_CLOCK_YEAR  8
#define XRTC_SET_CLOCK_CFG   9
#define XRTC_SET_CLOCK_ALL 0xff



typedef struct {
  uint8_t run;
  uint8_t sec;
  uint8_t min;
  uint8_t hour;
  uint8_t day;
  uint8_t date;
  uint8_t month;
  uint8_t year;
  uint8_t cfg;
} xrtc_block_t;



void xrtc_set_value(uint8_t index, uint8_t value);
void xrtc_set_clock(xrtc_block_t* blk);
uint8_t xrtc_set_busy(void);
xrtc_block_t* xrtc_get_monitor(void);

uint8_t xrtc_init(I2C_TypeDef* port);

//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_RC5_H
//-----------------------------------------------------------------------------
