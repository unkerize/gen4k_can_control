//---------------------------------------------------------------------------
#include "system.h"
#include "flt.h"
//---------------------------------------------------------------------------
// buf:
// [chan_0_in][chan_1_in]..[chan_SIZE_in] [sum_0][sum_1]..[sum_SIZE] [chan_0*][chan_1*]..[chan_SIZE*]
void filter_init(filter_t* inst, int16_t* in_buf, int16_t* out_buf, uint8_t chan_num, uint8_t exp, uint8_t* buf)
{
  inst->in_buf = in_buf;
  inst->out_buf = out_buf;
  inst->buf = buf;

  inst->chan_num = chan_num;
  inst->exp = exp;

  inst->size = 1 << exp;

  inst->sum = (int32_t*) ( ( ( (uint32_t) &buf[inst->size*2*chan_num]) + 4) & 0xfffffffc) ;
  
}

void filter_step(filter_t* inst)
{
  uint8_t ch;
  int16_t* buf; 
  int16_t value;
  
  for (ch = 0; ch < inst->chan_num; ch++)
  {
    value = inst->in_buf[ch];
    
    buf = (int16_t*) &inst->buf[(ch<<inst->exp)*2];

    inst->sum[ch] = inst->sum[ch] - buf[inst->cnt] + value;
    
    buf[inst->cnt] = value;
    
    inst->out_buf[ch] = inst->sum[ch] >> inst->exp;
  }
  
  inst->cnt++;
  
  if (inst->cnt == inst->size) inst->cnt = 0;
}
//---------------------------------------------------------------------------
