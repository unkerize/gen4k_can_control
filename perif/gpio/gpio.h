#ifndef _HKSYS_GPIO_H
#define _HKSYS_GPIO_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
// gpio options, bits
//  0..1 direction: 0=input, 1=output, 2=analog
//  2    output:    0=pushpull, 1= open-drain (npn)
//  3..4 input:     0=no pull, 1=pull up, 2=pull down
//  5..6 output speed: 0=low, 1=med, 2=hi
//  7    alternative:  0=non, 1=alter f
//  8..11 alter f number (cortex m0, m4)

// GPIO direction
#define _PIO_DIR_POS 0
#define _PIO_INPUT   0x00
#define _PIO_OUTPUT  0x01
#define _PIO_ANALOG  0x02

#define PIO_INPUT  (_PIO_INPUT  << _PIO_DIR_POS)
#define PIO_OUTPUT (_PIO_OUTPUT << _PIO_DIR_POS)
#define PIO_ANALOG (_PIO_ANALOG << _PIO_DIR_POS)

// GPIO output type
#define _PIO_OUT_TYPE_POS       2
#define _PIO_OUT_TYPE_PUSHPULL  0x00
#define _PIO_OUT_TYPE_OPENDRAIN 0x01

#define PIO_OUT_TYPE_PUSHPULL  (_PIO_OUT_TYPE_PUSHPULL  << _PIO_OUT_TYPE_POS)
#define PIO_OUT_TYPE_OPENDRAIN (_PIO_OUT_TYPE_OPENDRAIN << _PIO_OUT_TYPE_POS)

// GPIO input type
#define _PIO_IN_TYPE_POS 3
#define _PIO_IN_TYPE_NOPULL 0x00
#define _PIO_IN_TYPE_PULLUP 0x01
#define _PIO_IN_TYPE_PULLDN 0x02

#define PIO_IN_TYPE_NOPULL (_PIO_IN_TYPE_NOPULL << _PIO_IN_TYPE_POS)
#define PIO_IN_TYPE_PULLUP (_PIO_IN_TYPE_PULLUP << _PIO_IN_TYPE_POS)
#define PIO_IN_TYPE_PULLDN (_PIO_IN_TYPE_PULLDN << _PIO_IN_TYPE_POS)

// GPIO output speed
#define _PIO_OUT_SPEED_POS  5
#define _PIO_OUT_SPEED_LOW  0x00
#define _PIO_OUT_SPEED_MED  0x01
#define _PIO_OUT_SPEED_HIGH 0x02

#define PIO_OUT_SPEED_LOW  (_PIO_OUT_SPEED_LOW  << _PIO_OUT_SPEED_POS)
#define PIO_OUT_SPEED_MED  (_PIO_OUT_SPEED_MED  << _PIO_OUT_SPEED_POS)
#define PIO_OUT_SPEED_HIGH (_PIO_OUT_SPEED_HIGH << _PIO_OUT_SPEED_POS)

// GPIO alterF
#define _PIO_ALTERF_POS     7
#define PIO_ALTERF_NUM_POS  8

#define _PIO_ALTERF_NON   0x00
#define _PIO_ALTERF_ALTER 0x01
#define PIO_ALTERF_NON    (_PIO_ALTERF_NON   << _PIO_ALTERF_POS)
#define PIO_ALTERF_ALTER  (_PIO_ALTERF_ALTER << _PIO_ALTERF_POS)

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#define GPIO_NON 0xFF

#define GPIO_PA  0x00
#define GPIO_PB  0x01
#define GPIO_PC  0x02
#define GPIO_PD  0x03
#define GPIO_PE  0x04
#define GPIO_PF  0x05
#define GPIO_PG  0x06

//#define GPIO_PH  0x08
//#define GPIO_PI  0x09
//#define GPIO_PJ  0x0A
//#define GPIO_PK  0x0B

//-------------------------------------------------------------------------
void gpio_cfg(GPIO_TypeDef* port,uint8_t pin, uint32_t pin_cfg);
//-------------------------------------------------------------------------
// lgpioP = port gpioPA..gpioPF
void gpio_clk_en(GPIO_TypeDef* port);
//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
//GPIO_TypeDef* gpioGetPort(uint8_t lgpioP);
//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_GPIO_H
//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
