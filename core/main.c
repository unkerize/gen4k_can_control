
#include "system.h"
//#include "app.h"

void app_init(void);

int main( void )
{
  sys_init();

  app_init();

  while(1)
  {
    sync_main();

    st_main();

#if SYS_RTS_SIZE != 0
    rts_main();
#endif
  }
}


void SystemInit(void)
{
  // FP coprocessor enable
  #if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
    SCB->CPACR |= ((3UL << 10*2)|(3UL << 11*2));  /* set CP10 and CP11 Full Access */
  #endif
}
