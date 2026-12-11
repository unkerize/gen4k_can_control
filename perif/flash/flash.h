//---------------------------------------------------------------------------
#ifndef _HKSYS_FLASH_H
#define _HKSYS_FLASH_H

#ifdef __cplusplus
 extern "C" {
#endif

//---------------------------------------------------------------------------
#include "system.h"
#include "flash_drv.h"
//---------------------------------------------------------------------------
#define FLASH_CHECK_CRC    (1<<0)
#define FLASH_REWRITE      (1<<1)

#define FLASH_ERR_OK   0
#define FLASH_ERR_BUSY 1
#define FLASH_ERR_INST 2
#define FLASH_ERR_CRC  3
#define FLASH_ERR_RAM_NULL   4
#define FLASH_ERR_SIZE_NULL  5
#define FLASH_ERR_SIZE_LARGE 6
#define FLASH_ERR_DEFAULT_INCORRECT 7


uint8_t flash_init(uint8_t inst, void* ram_data, void* ram_default, uint16_t size, uint16_t options);
uint8_t flash_write(uint8_t inst, void* ram_data, uint16_t size, uint16_t options);
uint8_t flash_busy(void);
void* flash_get_addr(uint8_t inst);
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HKSYS_FLASH_H

