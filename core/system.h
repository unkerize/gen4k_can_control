#ifndef _HKSYS_SYSTEM_H
#define _HKSYS_SYSTEM_H

#ifdef __cplusplus
 extern "C" {
#endif
//-------------------------------------------------------------------------
// select chip harware abstraction file
#include <stdint.h>
//-------------------------------------------------------------------------
// system constants

//CLK defined options
#define CLK_HSI 0
#define CLK_HSE 1
#define CLK_PLL 2

#define KHZ 1000
#define MHZ 1000000

/*
// CLK_SOURCE: [0], [1], CLK_PLL[2]

main osc source
#define _OSC_HSI     1
#define _OSC_HSE     2

// ahb clk source
#define _CLK_AHB_HSI 1
#define _CLK_AHB_HSE 2
#define _CLK_AHB_PLL 3
//-------------------------------------------------------------------------
#define _RTC_CRYSTAL 32768
*/

//-------------------------------------------------------------------------
#define NULL 0

// st const
#define SYS_STF_NOCALL 0
#define SYS_STF_EVENT  1
#define SYS_STF_RING   2

#define SYS_STF_100Hz  3
#define SYS_STF_10Hz   4
#define SYS_STF_1Hz    5
#define SYS_STF_1kHz   6

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
#define SYS_ERR_RTS_INDX 1
#define SYS_ERR_RTS_OVF  2
#define SYS_ERR_ST_OVF   3

#define SYS_HEAP_OVF 4      // heap overflow

#define SYS_ERR_PERIF_PAR 5 // perophery incorrect parameter
#define SYS_ERR_DMA_CROSS 6 // perophery incorrect parameter

#define SYS_ERR_UNSUPPORTED 7 // if function or perif unsupported

//#define ser_no_err    0
//#define ser_st_ovf    1
//#define ser_rts_ovf   2
//#define ser_dma_cross 3
#define ser_heap_err  4

//#define ser_adc_cross  5
//#define ser_adc_expnum 6
//#define ser_adc_param  7

//#define ser_par_err   8
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------

// function pointer type
typedef void (*fptr)(void)   ;  // pointer to task
// function pointer type
typedef void (*fpptr)(uint32_t)   ;  // pointer to task
// st list structure
typedef struct {
  uint8_t flags;
  fpptr handler;         // pointer to task
  uint32_t tag;
} st_task_t;
//-----------------------------------------------------------------------
//-------------------------------------------------------------------------
#define _RTS_SAVE_SIZE 11 // R3..R12, PSR, RET

#define RTS_ACTIVE   (1<<0)
#define RTS_SKIP     (1<<1)
#define RTS_EVENT    (1<<2)
#define RTS_DELAY    (1<<3)
#define RTS_TIMER    (1<<4)

typedef struct {
  uint32_t flags;
//  uint32_t retcode;
  uint32_t* SP;
  uint32_t delay;

  fptr task;
  uint32_t* stack;

  uint32_t timer_start;
  uint32_t timer;
} rts_t ;
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
#include "config.h"
#include "chipsel.h"
#include "clk.h"
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
#if SYS_RTS_SIZE != 0
void rts_main(void);
void rts_init(void);
void rts_tick(void);

void rts_delay(uint16_t msDelay);
void rts_wait(void);
void rts_set_event(uint8_t task);
void rts_reset_event(void);

void rts_skip(void);

void rts_sleep(void);
void rts_wake(uint8_t task_index_l);

uint8_t rts_get_task_id(void);
void rts_reset_thread(uint8_t task_index_l, uint32_t activity);
void rts_reset(uint32_t activity);

void rts_set_timer(uint32_t period);
void rts_reset_timer(void);


//uint8_t rts_add_thread(fptr task, uint32_t* stack_top, uint32_t activity);
uint8_t rts_add_thread(fptr task, uint32_t* stack, uint32_t stack_size, uint32_t activity);

#endif
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// st
uint8_t st_add_task(fpptr stHandler, uint8_t stTaskFlags);
void    st_set_event(uint8_t taskID, uint32_t tag);
uint8_t st_get_task_id(void);

void st_sleep_task(uint8_t task);
void st_activate_task(uint8_t task, uint8_t stTaskFlags);
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// system
void sys_init(void);
void sync_main(void);
void st_main(void);
//void rtsMain(void);

extern void sysErrHandler(uint32_t err);

//void sys_us_delay(uint16_t us_del);
//void sys_start_ticks(void);
//uint32_t sys_get_ticks(void);
void tick_delay_us(uint32_t us_del);
uint32_t tick_get_count(void);


//-------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif  // _HKSYS_SYSTEM_H



