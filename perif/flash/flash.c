//------------------------------------------------------------------------
// FLASH
//------------------------------------------------------------------------
#include "system.h"
#include "flash.h"
#include "crc.h"
#include <string.h>

uint32_t flash_addr_ram;
uint32_t flash_addr_flash;
uint16_t flash_cnt;
uint16_t flash_write_size;
uint8_t  flash_busy_flag;
uint8_t  flash_init_done;

void* flash_get_addr(uint8_t inst)
{
  return (void*) (FLASH_START + FLASH_DEV_SIZE - FLASH_PAGE_SIZE*(1+inst) );
}

uint8_t flash_write(uint8_t inst, void* ram_data, uint16_t size, uint16_t options)
{
  uint16_t  crc;
  uint8_t*  ram;

  if (ram_data == 0) return FLASH_ERR_RAM_NULL;

  if (size == 0) return FLASH_ERR_SIZE_NULL;

  if (size > FLASH_PAGE_SIZE) return FLASH_ERR_SIZE_LARGE;

  if (flash_busy_flag) return FLASH_ERR_BUSY;

  flash_busy_flag = 1;

  flash_cnt = 0;

  flash_addr_ram = (uint32_t) ram_data;
  flash_addr_flash = (uint32_t) flash_get_addr(inst);

  flash_write_size = size;

  if (options & FLASH_CHECK_CRC)
  {
    ram = (void*) flash_addr_ram;

    crc = calcCRC16(ram, flash_write_size - 2);

    ram[flash_write_size-2] = crc & 0xff;
    ram[flash_write_size-1] = (crc >> 8);
  }

  flash_drv_start_prog(inst);

  return FLASH_ERR_OK;
}

uint8_t flash_busy(void)
{
  return flash_busy_flag;
}


void FLASH_IRQHandler(void)
{
  uint8_t* source;

#if FLASH_TYPE == 0   // 16-bit access
  uint16_t* dest;
#elif FLASH_TYPE == 1 // 32+32-bit acces
  uint32_t* dest;
  uint32_t temp[2];
#else
  #error "FLASH_TYPE undefined"
#endif

  flash_drv_reset_int();

  if (flash_cnt >= flash_write_size)
  {
    flash_drv_close_prog();

    flash_busy_flag = 0;
  } else
  {
    flash_drv_continue_prog();

    source = (void*) (flash_addr_ram   + flash_cnt);
    dest   = (void*) (flash_addr_flash + flash_cnt);

#if FLASH_TYPE == 0
    dest[0] = source[0] | (source[1] << 8);
    flash_cnt = flash_cnt + 2;
#elif FLASH_TYPE == 1
    memcpy(temp, source,  8);
    dest[0] = temp[0];
    dest[1] = temp[1];
    flash_cnt = flash_cnt + 8;
#endif
  }
}

uint8_t flash_init(uint8_t inst, void* ram_data, void* ram_default,
                  uint16_t size, uint16_t options)
{
  uint16_t temp;
  uint8_t* buf;

  if (ram_data == 0) return FLASH_ERR_RAM_NULL;

  if (size == 0) return FLASH_ERR_SIZE_NULL;
  if (size > FLASH_PAGE_SIZE) return FLASH_ERR_SIZE_LARGE;

  if (flash_busy_flag) return FLASH_ERR_BUSY;

  if ( (options & FLASH_CHECK_CRC) && (ram_default == 0) ) return FLASH_ERR_DEFAULT_INCORRECT;

//  flash_drv_init();
  if (flash_init_done == 0) {flash_drv_init(); flash_init_done = 1;}
  

  memcpy(ram_data, flash_get_addr(inst), size);

  if ( (options & FLASH_CHECK_CRC) == 0) return 0;

  if (options & FLASH_CHECK_CRC)
  {
    buf = ram_data;

    memcpy(&temp, &buf[size-2], 2);

    if (calcCRC16(ram_data, size-2) != temp)
    {
      memcpy(ram_data, ram_default, size);

      if (options & FLASH_REWRITE) flash_write(inst, ram_data, size, options);

      return  FLASH_ERR_CRC;
    }
    else
    {
      return FLASH_ERR_OK;
    }
  }

  return 0;
}
