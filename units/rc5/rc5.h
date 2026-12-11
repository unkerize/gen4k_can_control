//-----------------------------------------------------------------------------
#ifndef _HK_RC5_H
#define _HK_RC5_H

#ifdef __cplusplus
 extern "C" {
#endif
//-----------------------------------------------------------------------------
#include "system.h"


void rc5_int_handler(void);
uint16_t rc5_get_code(void);
uint16_t rc5_get_key(void);
void rc5_init(TIM_TypeDef* tim, uint8_t chn, fpptr press_h, fpptr hold_h);

//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_RC5_H
//-----------------------------------------------------------------------------
