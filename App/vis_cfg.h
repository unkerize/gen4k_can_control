//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_VIS_CFG_H
#define _HK_VIS_CFG_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------

#define VIS_BLINK_CONST 30 //100Hz

#define VIS_FRAME_HZ   50  // draw rate (vis_output task 100 Hz / 2), 100 Hz must be divisible by it

// I2C pins for bus recovery after error (SSD1306 on I2C2: PA9 SCL, PA8 SDA)
#define VIS_I2C_SCL_PORT GPIOA
#define VIS_I2C_SCL_PIN  9
#define VIS_I2C_SDA_PORT GPIOA
#define VIS_I2C_SDA_PIN  8
#define VIS_TIMEOUT_S  60  // menu: no keys -> cancel edit, back to work screen (0 - off)
#define VIS_DEPTH      4   // max nesting of groups (root = 1)
#define VIS_MSG_MS     2000 // default time of message (check error, command result)

//#define VIS_MINMAX_LONG

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_VIS_CFG_H
