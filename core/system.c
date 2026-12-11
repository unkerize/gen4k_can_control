#include "system.h"
#include "clk.h"
#include "dma.h"
#include "perif.h"
#include "remap.h"

#include <stdlib.h>
#include "pins.h"

//---------------------------------------------------------------------------
// system sync systick
#define SYS_SYNC_FREQ      1000
#define SYS_SYNC_PRESCALE  1
#define SYS_TICK_PULS_MHZ (F_CPU/1000000)

#if defined(SYS_SYNC_PRESCALE) && (SYS_SYNC_PRESCALE == 8)
  #define SYS_TICK_CORE_PRES 0
#elif defined(SYS_SYNC_PRESCALE) && (SYS_SYNC_PRESCALE == 1)
  #define SYS_TICK_CORE_PRES 1
#else
  #error "SYS_SYNC_PRESCALE Incorrect"
#endif

#if (SYS_TICK_PULS_MHZ == 0)
  #error "SYS_TICK Fail. F_CPU < 1MHz"
#endif

#define SYS_TICK_MAX    (F_CPU/SYS_SYNC_PRESCALE/SYS_SYNC_FREQ)-1
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// Check Sys defs
#ifndef SYS_RTS_SIZE
  #error "SYS_RTS_SIZE Undefined"
#endif

#ifndef SYS_ST_SIZE
  #error "SYS_ST_SIZE Undefined"
#endif

#ifndef F_CPU
  #error "CLK System Error"
#endif
//---------------------------------------------------------------------------
// sync variables
//---------------------------------------------------------------------------
static uint8_t sync_1Hz_div_counter   = 10;
static uint8_t sync_10Hz_div_counter  = 10;
static uint8_t sync_100Hz_div_counter = 10;

static uint8_t sync_1kHz_counter  = 0;
static uint8_t sync_100Hz_counter = 0;
static uint8_t sync_10Hz_counter  = 0;
static uint8_t sync_1Hz_counter   = 0;

static uint8_t sync_1kHz_num  = 0;
static uint8_t sync_100Hz_num = 0;
static uint8_t sync_10Hz_num  = 0;
static uint8_t sync_1Hz_num   = 0;

//uint8_t sync_flags[2];

static volatile uint8_t  sync_tick;
static volatile uint32_t sys_tick_ovf;


//int32_t sync_save_ticks;

//-----------------------------------------------------------------------------
// st variables
//-----------------------------------------------------------------------------
static st_task_t st_task[SYS_ST_SIZE];
static uint8_t   st_cnt = 0;
static uint8_t   st_num = 0;
//-----------------------------------------------------------------------------
// rts variables
//-----------------------------------------------------------------------------
#if SYS_RTS_SIZE != 0

static rts_t     rts_thread[SYS_RTS_SIZE];
static uint8_t   rts_num = 0;
static uint8_t   rts_cnt = 0;

#endif
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// sync Main
//--------------------------------------------------------------------------
void sync_main(void)
{
  if (sync_tick == 0) return;

  sync_tick = 0;

#if SYS_RTS_SIZE != 0
  rts_tick();
#endif

  if (sync_1kHz_counter == 0) sync_1kHz_counter = sync_1kHz_num;

  // 1kHz entry
  if (--sync_100Hz_div_counter == 0)
  {
  // 100Hz entry
    sync_100Hz_div_counter = 10;

    if (sync_100Hz_counter == 0) sync_100Hz_counter = sync_100Hz_num;

    if (--sync_10Hz_div_counter == 0)
    {
  // 10Hz entry
      sync_10Hz_div_counter = 10;

      if (sync_10Hz_counter == 0) sync_10Hz_counter = sync_10Hz_num;

      if (--sync_1Hz_div_counter == 0)
      {

  // 1Hz entry
        sync_1Hz_div_counter = 10;

        if (sync_1Hz_counter == 0) sync_1Hz_counter = sync_1Hz_num;
      }
    }
  }

}
//-----------------------------------------------------------------------------
// st manager (sequential task switcher)
//-----------------------------------------------------------------------------
void st_set_event(uint8_t taskID, uint32_t tag)
{
  st_task[taskID].flags = 1;
  st_task[taskID].tag = tag;
}
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
uint8_t st_add_task(fpptr stHandler, uint8_t stTaskFlags)
{

  if (st_num  == SYS_ST_SIZE) sysErrHandler(SYS_ERR_ST_OVF);

  switch (stTaskFlags)
  {
  case SYS_STF_EVENT:
       break;

  case SYS_STF_1kHz:
       sync_1kHz_num++;
       break;

  case SYS_STF_100Hz:
       sync_100Hz_num++;
       break;

  case SYS_STF_10Hz:
       sync_10Hz_num++;
       break;

  case SYS_STF_1Hz:
       sync_1Hz_num++;
       break;

  case SYS_STF_RING:
       break;
  }

  st_task[st_num].handler = stHandler;

  if (stTaskFlags == SYS_STF_EVENT) st_task[st_num].flags = 0;
    else st_task[st_num].flags = stTaskFlags;

  return(st_num++);
}
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void st_sleep_task(uint8_t task)
{
  if (st_task[task].flags == SYS_STF_EVENT) return;

  st_task[task].flags = 0;
}
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void st_activate_task(uint8_t task, uint8_t stTaskFlags)
{
  if (st_task[task].flags != 0) return;

  st_task[task].flags = stTaskFlags;
}

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
void st_main(void)
{
  if (st_num == 0) return;

  if (st_cnt == st_num) st_cnt = 0;

  if (st_task[st_cnt].flags == 0)  {st_cnt++; return;}

  switch(st_task[st_cnt].flags) {

  case SYS_STF_EVENT:
    st_task[st_cnt].flags = 0;
    st_task[st_cnt].handler(st_task[st_cnt].tag);
    break;

  case SYS_STF_1kHz:
    if ( sync_1kHz_counter > 0 )
    {
      st_task[st_cnt].handler(st_task[st_cnt].tag);
      sync_1kHz_counter--;
    }
    break;

  case SYS_STF_100Hz:
    if ( sync_100Hz_counter > 0 )
    {
      st_task[st_cnt].handler(st_task[st_cnt].tag);
      sync_100Hz_counter--;
    }
    break;

  case SYS_STF_10Hz:
    if ( sync_10Hz_counter > 0 )
    {
      st_task[st_cnt].handler(st_task[st_cnt].tag);
      sync_10Hz_counter--;
    }
    break;

  case SYS_STF_1Hz:
    if ( sync_1Hz_counter > 0 )
    {
      st_task[st_cnt].handler(st_task[st_cnt].tag);
      sync_1Hz_counter--;
    }
    break;

  case SYS_STF_RING:
    st_task[st_cnt].handler(st_task[st_cnt].tag);
    break;

  }

  st_cnt++;
}
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
inline uint8_t st_get_task_id(void) { return st_cnt;}
//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------
//-------------------------------------------------
// chip clock system: init
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// RTS
#if SYS_RTS_SIZE != 0
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
extern void rts_entry(void* lPtr);
extern void rts_exit(void* lPtr);
extern void rts_move_regs(fptr task, uint32_t* sstack_end);

void rts_set_timer(uint32_t period)
{
  rts_thread[rts_cnt].timer_start = tick_get_count();

  rts_thread[rts_cnt].timer = period;
}

void rts_reset_timer(void)
{
  rts_thread[rts_cnt].timer = 0;

  rts_thread[rts_cnt].flags &= ~(RTS_TIMER);
}

void rts_main(void)
{
  uint8_t i;

  if (rts_num == 0) return;

  for (i = 0; i < rts_num; i++)
  {
    if (rts_thread[i].timer == 0) continue;

    if ( (tick_get_count() -  rts_thread[i].timer_start) >= rts_thread[i].timer) rts_thread[i].flags |= (RTS_TIMER | RTS_ACTIVE);
  }

  if (rts_thread[rts_cnt].flags & RTS_ACTIVE)
  {
    if (rts_thread[rts_cnt].flags & RTS_SKIP)  rts_thread[rts_cnt].flags &= ~(RTS_SKIP);

    if (rts_thread[rts_cnt].flags & RTS_DELAY) rts_thread[rts_cnt].flags &= ~(RTS_DELAY);

    if (rts_thread[rts_cnt].flags & RTS_EVENT) {}

    if (rts_thread[rts_cnt].flags & RTS_TIMER) {}

    rts_thread[rts_cnt].flags &= ~(RTS_ACTIVE);
    rts_entry(&rts_thread[rts_cnt].SP);
  };

  if (++rts_cnt == rts_num) rts_cnt = 0;
}

void rts_tick(void)
{
  uint8_t i;

  if (rts_num == 0) return;

  for (i = 0; i < rts_num; i++)
  {
    if (rts_thread[i].delay)
    {
      rts_thread[i].delay--;

      if (rts_thread[i].delay == 0) rts_thread[i].flags |= (RTS_DELAY | RTS_ACTIVE);
    }
  }
}

void rts_delay(uint16_t delay_l)
{
  if (delay_l == 0) return;

  rts_thread[rts_cnt].delay = delay_l;

  rts_exit(&rts_thread[rts_cnt].SP);
}

void rts_skip(void)
{
  rts_thread[rts_cnt].flags |= RTS_ACTIVE | RTS_SKIP;

  rts_exit(&rts_thread[rts_cnt].SP);
}

void rts_sleep(void)
{
  rts_thread[rts_cnt].flags = 0;

  rts_exit(&rts_thread[rts_cnt].SP);
}

void rts_set_event(uint8_t task_index_l)
{
  if (task_index_l > (rts_num-1) ) sysErrHandler(SYS_ERR_RTS_INDX);

  rts_thread[task_index_l].flags |= RTS_ACTIVE | RTS_EVENT;
}

void rts_reset_event(void)
{
  rts_thread[rts_cnt].flags &= ~(RTS_EVENT);
}


void rts_wake(uint8_t task_index_l)
{
  if (task_index_l > (rts_num-1) ) sysErrHandler(SYS_ERR_RTS_INDX);

  rts_thread[task_index_l].flags |= RTS_ACTIVE;
}


uint8_t rts_add_thread(fptr task, uint32_t* stack, uint32_t stack_size, uint32_t activity)
{
  uint32_t* steck_p;

  steck_p = &stack[stack_size-1];

  if (rts_num == SYS_RTS_SIZE) sysErrHandler(SYS_ERR_RTS_OVF);

  rts_move_regs(task, steck_p);
  rts_thread[rts_num].SP = steck_p - _RTS_SAVE_SIZE;
  if (activity) rts_thread[rts_num].flags |= RTS_ACTIVE;
  rts_thread[rts_num].delay = 0;
//  rts_thread[rts_num].retcode = 0;

  rts_thread[rts_num].task = task;
  rts_thread[rts_num].stack = steck_p;

  return(rts_num++);
}

void rts_wait(void)
{
  rts_exit(&rts_thread[rts_cnt].SP);
}

uint8_t rts_get_thread_id(void) {return rts_cnt;}

void rts_reset_thread(uint8_t task_index_l, uint32_t activity)
{
  if (task_index_l > (rts_num-1) ) sysErrHandler(SYS_ERR_RTS_INDX);

  rts_move_regs(rts_thread[task_index_l].task, rts_thread[task_index_l].stack);
  rts_thread[task_index_l].SP = rts_thread[task_index_l].stack - _RTS_SAVE_SIZE;
  if (activity) rts_thread[rts_num].flags |= RTS_ACTIVE;
//  rts_thread[task_index_l].flags = activity;
  rts_thread[task_index_l].delay = 0;
//  rts_thread[task_index_l].retcode = 0;
}

void rts_reset(uint32_t activity)
{
  rts_move_regs(rts_thread[rts_cnt].task, rts_thread[rts_cnt].stack);
  rts_thread[rts_cnt].SP = rts_thread[rts_cnt].stack - _RTS_SAVE_SIZE;
  if (activity) rts_thread[rts_num].flags |= RTS_ACTIVE;
//  rts_thread[rts_cnt].flags = activity;
  rts_thread[rts_cnt].delay = 0;
//  rts_thread[rts_cnt].retcode = 0;

  rts_exit(&rts_thread[rts_cnt].SP);
}

void rts_init(void)
{
}

#endif
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// SYS_SYNC
void SysTick_Handler(void)
{
  sync_tick = 1;

  sys_tick_ovf = sys_tick_ovf + 1000;
}

// count in usec
uint32_t tick_get_count(void)
{
  uint32_t cnt;
  uint32_t ovf;

  cnt = SysTick->VAL;
  ovf = sys_tick_ovf;

  if (SysTick->VAL > cnt) {cnt = SysTick->VAL; ovf = sys_tick_ovf;}

  return ovf + (SYS_TICK_MAX - cnt) / SYS_TICK_PULS_MHZ;
}


//-----------------------------------------------------------------------------
// sync startup initialization
//-----------------------------------------------------------------------------
void sync_init(void)
{
  SysTick->VAL  = SYS_TICK_MAX; //SYS_SYNC_RELOAD;
  SysTick->LOAD = SYS_TICK_MAX;  //SYS_SYNC_RELOAD;
  SysTick->CTRL = SysTick_CTRL_ENABLE_Msk  | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_CLKSOURCE_Msk*SYS_TICK_CORE_PRES;
}
//-----------------------------------------------------------------------------
// chip clock system init, interrupt controller init
//-----------------------------------------------------------------------------
void tick_delay_us(uint32_t us_del)
{
  int32_t start, period;

  start = tick_get_count();

  do
  {
    period = tick_get_count() - start;
  } while (period < us_del);
}

//-----------------------------------------------------------------------------
void nvic_init(void)
{
  uint16_t i;

//  __disable_irq();

  NVIC_SetPriority(SysTick_IRQn, 0xff);

  for (i = 0; i < 256; i++) NVIC_SetPriority( (IRQn_Type) i , 0xff);

//  __enable_irq();

}
//-------------------------------------------------
void sys_init(void)
{
  clk_init();

  syscfg_clk_init();

  nvic_init();

  sync_init();

  remap_init();

  dma_init();

#if SYS_RTS_SIZE != 0
  rts_init();
#endif
}
