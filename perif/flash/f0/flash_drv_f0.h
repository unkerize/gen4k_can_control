//---------------------------------------------------------------------------
#ifndef _HK_FLASH_DRV_F0_H
#define _HK_FLASH_DRV_F0_H
//---------------------------------------------------------------------------
#ifdef __cplusplus
 extern "C" {
#endif
//---------------------------------------------------------------------------
#include "system.h"
//---------------------------------------------------------------------------
#ifndef FLASH_PAGE_SIZE
  #error "Flash cfg not defined!"
#endif

#ifndef FLASH_PAGE_NUM
  #error "Flash cfg not defined!"
#endif
//---------------------------------------------------------------------------
#ifndef FLASH_KEY1
#define FLASH_KEY1  0x45670123
#define FLASH_KEY2  0xCDEF89AB
#endif
//---------------------------------------------------------------------------
#define FLASH_DEV_SIZE (FLASH_PAGE_SIZE*FLASH_PAGE_NUM)
#define FLASH_START (0x08000000)
#define FLASH_TYPE 0
//---------------------------------------------------------------------------
#define flash_drv_init() {FLASH->KEYR = FLASH_KEY1; FLASH->KEYR = FLASH_KEY2; NVIC_EnableIRQ(FLASH_IRQn);} // other
#define flash_drv_close_prog() {FLASH->CR &= ~(FLASH_CR_EOPIE | FLASH_CR_PG);} // F030, F051, F103, F303, F334
#define flash_drv_continue_prog() {FLASH->CR |= FLASH_CR_PG;} // F030, F051, F103, F303, F334
#define flash_drv_reset_int() {FLASH->SR |= FLASH_SR_EOP; FLASH->CR &= ~(FLASH_CR_PER | FLASH_CR_STRT);} // F030, F051, F103, F303, F334
#define flash_drv_start_prog(instance) {FLASH->CR &= ~(FLASH_CR_PG | FLASH_CR_STRT); FLASH->CR |= FLASH_CR_PER; FLASH->AR = (FLASH_START + FLASH_DEV_SIZE - FLASH_PAGE_SIZE*(1+instance) ); FLASH->CR |= FLASH_CR_EOPIE; FLASH->CR |= FLASH_CR_STRT; } // F030, F051, F103, F303, F334
//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus
//---------------------------------------------------------------------------
#endif //_HK_FLASH_DRV_F0_H
//---------------------------------------------------------------------------
