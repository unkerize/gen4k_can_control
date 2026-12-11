//---------------------------------------------------------------------------
#ifndef _HK_PWRDN_H
#define _HK_PWRDN_H

#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#define PWRDN_SLEEP    0
#define PWRDN_STOP     1
#define PWRDN_STOP_0   1
#define PWRDN_STOP_1   2
#define PWRDN_STANDBY  3

void pwrdn_set(uint8_t pwrdn_mode);
void pwrdn_entry(void);
void pwrdn_init(void);

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_PWRDN_H
//---------------------------------------------------------------------------
