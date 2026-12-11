//---------------------------------------------------------------------------
#ifndef _HKSYS_EXTI_H
#define _HKSYS_EXTI_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define EXTI_CFG_FALLING (1 << 0)
#define EXTI_CFG_RISING  (1 << 1)
#define EXTI_CFG_ENABLE  (1 << 2)
//---------------------------------------------------------------------------
void exti_init(void); // enables nvicInt
void exti_set_en(uint8_t pin, uint8_t en);
void exti_setup(uint8_t port, uint8_t pin, uint8_t cfg);
uint8_t exti_check(uint8_t pin);
void exti_reset(uint8_t pin);

uint8_t exti_check_rise(uint8_t pin);
uint8_t exti_check_fall(uint8_t pin);
void exti_reset_rise(uint8_t pin);
void exti_reset_fall(uint8_t pin);
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_EXTI_H


//-------------------------------------------------------------------------
