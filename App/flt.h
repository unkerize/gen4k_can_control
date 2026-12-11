//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_FLT_H
#define _HK_FLT_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define get_filter_size(chan_num, exp) ( (2*(1<<exp)*chan_num) + (chan_num+1)*4)

typedef struct {
  int16_t* in_buf;
  int16_t* out_buf;

  uint8_t* buf;

  uint8_t chan_num;
  uint8_t exp;

  int32_t* sum;

  uint16_t size;
  uint16_t cnt;
} filter_t;


void filter_init(filter_t* inst, int16_t* in_buf, int16_t* out_buf, uint8_t chan_num, uint8_t exp, uint8_t* buf);
void filter_step(filter_t* inst);


//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_FLT_H
