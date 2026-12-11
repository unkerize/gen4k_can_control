#include "system.h"
#include "gpio.h"
//---------------------------------------------------------------------------
//----------------------------------------------
// F0
#if defined (STM32F030x6) || \
    defined (STM32F030x8) || \
    defined (STM32F030xC) || \
    defined (STM32F070x6) || \
    defined (STM32F070xB) || \
    defined (STM32F031x6) || \
    defined (STM32F051x8) || \
    defined (STM32F071xB) || \
    defined (STM32F091xC) || \
    defined (STM32F042x6) || \
    defined (STM32F072xB) || \
    defined (STM32F038xx) || \
    defined (STM32F048xx) || \
    defined (STM32F058xx) || \
    defined (STM32F078xx) || \
    defined (STM32F098xx)

  #include "f0\gpio_drv_f0.c"
#endif
//---------------------------------------------------------------------------
// G0
#if defined (STM32G030xx) || \
    defined (STM32G031xx) || \
    defined (STM32G041xx) || \
    defined (STM32G050xx) || \
    defined (STM32G051xx) || \
    defined (STM32G061xx) || \
    defined (STM32G070xx) || \
    defined (STM32G071xx) || \
    defined (STM32G081xx) || \
    defined (STM32G0B0xx) || \
    defined (STM32G0B1xx) || \
    defined (STM32G0C1xx)

  #include "g0\gpio_drv_g0.c"
#endif
//---------------------------------------------------------------------------
// F1
#if defined (STM32F10X_LD)    || \
    defined (STM32F10X_MD)    || \
    defined (STM32F10X_HD)    || \
    defined (STM32F10X_XL)    || \
    defined (STM32F10X_CL)    || \
    defined (STM32F10X_LD_VL) || \
    defined (STM32F10X_MD_VL) || \
    defined (STM32F10X_HD_VL)

  #include "f1\gpio_drv_f1.c"
#endif
//---------------------------------------------------------------------------
// F3
#if defined (STM32F301x8) || \
    defined (STM32F302x8) || \
    defined (STM32F302xC) || \
    defined (STM32F302xE) || \
    defined (STM32F303x8) || \
    defined (STM32F303xC) || \
    defined (STM32F303xE) || \
    defined (STM32F373xC) || \
    defined (STM32F334x8) || \
    defined (STM32F318xx) || \
    defined (STM32F328xx) || \
    defined (STM32F358xx) || \
    defined (STM32F378xx) || \
    defined (STM32F398xx)

  #include "f3\gpio_drv_f3.c"
#endif
//---------------------------------------------------------------------------
// G4
#if defined (STM32G431xx) || \
    defined (STM32G441xx) || \
    defined (STM32G471xx) || \
    defined (STM32G473xx) || \
    defined (STM32G483xx) || \
    defined (STM32G474xx) || \
    defined (STM32G484xx) || \
    defined (STM32GBK1CB) || \
    defined (STM32G491xx) || \
    defined (STM32G4A1xx)

  #include "g4\gpio_drv_g4.c"
#endif
//---------------------------------------------------------------------------
// F4
#if defined (STM32F401xC) || \
    defined (STM32F401xE) || \
    defined (STM32F405xx) || \
    defined (STM32F407xx) || \
    defined (STM32F410Cx) || \
    defined (STM32F410Rx) || \
    defined (STM32F410Tx) || \
    defined (STM32F411xE) || \
    defined (STM32F412Cx) || \
    defined (STM32F412Rx) || \
    defined (STM32F412Vx) || \
    defined (STM32F412Zx) || \
    defined (STM32F413xx) || \
    defined (STM32F415xx) || \
    defined (STM32F417xx) || \
    defined (STM32F423xx) || \
    defined (STM32F427xx) || \
    defined (STM32F429xx) || \
    defined (STM32F437xx) || \
    defined (STM32F439xx) || \
    defined (STM32F446xx) || \
    defined (STM32F469xx) || \
    defined (STM32F479xx)

  #include "f4\gpio_drv_f4.c"
#endif
//---------------------------------------------------------------------------
// F7
#if defined (STM32F722xx) || \
    defined (STM32F723xx) || \
    defined (STM32F730xx) || \
    defined (STM32F732xx) || \
    defined (STM32F733xx) || \
    defined (STM32F745xx) || \
    defined (STM32F746xx) || \
    defined (STM32F750xx) || \
    defined (STM32F756xx) || \
    defined (STM32F765xx) || \
    defined (STM32F767xx) || \
    defined (STM32F769xx) || \
    defined (STM32F777xx) || \
    defined (STM32F779xx)

  #include "f7\gpio_drv_f7.c"
#endif
//---------------------------------------------------------------------------
// H7
#if defined (STM32H723xx)  || \
    defined (STM32H725xx)  || \
    defined (STM32H730xx)  || \
    defined (STM32H730xxQ) || \
    defined (STM32H733xx)  || \
    defined (STM32H735xx)  || \
    defined (STM32H742xx)  || \
    defined (STM32H743xx)  || \
    defined (STM32H745xx)  || \
    defined (STM32H747xx)  || \
    defined (STM32H750xx)  || \
    defined (STM32H753xx)  || \
    defined (STM32H755xx)  || \
    defined (STM32H757xx)  || \
    defined (STM32H7A3xx)  || \
    defined (STM32H7A3xxQ) || \
    defined (STM32H7B0xx)  || \
    defined (STM32H7B0xxQ) || \
    defined (STM32H7B3xx)  || \
    defined (STM32H7B3xxQ)

  #include "H7\gpio_drv_H7.c"
#endif
//---------------------------------------------------------------------------

/*
GPIO_TypeDef* gpioGetPort(uint8_t lgpioP)
{
  switch (lgpioP)
  {
    case gpioPA: return GPIOA;
    case gpioPB: return GPIOB;
    case gpioPC: return GPIOC;
    case gpioPD: return GPIOD;
    case gpioPE: return GPIOE;
#if defined(RCC_APB2ENR_IOPFEN)
    case gpioPF: return GPIOF;
#endif

#if defined(RCC_APB2ENR_IOPGEN)
    case gpioPG: return GPIOG;
#endif
    default: return 0;
  }
}
*/



