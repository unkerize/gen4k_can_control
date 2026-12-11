//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_VIS_H
#define _HK_VIS_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
#include "vis_cfg.h"
//---------------------------------------------------------------------------
// item types
#define VIS_ITM_I8    0
#define VIS_ITM_I16   1
#define VIS_ITM_F     2  // float, edited as integer raw = value * 10^dp
#define VIS_ITM_LIST  3  // uint8 index, shown as list[value]
#define VIS_ITM_I32   4
#define VIS_ITM_U8    5
#define VIS_ITM_U16   6
#define VIS_ITM_CMD   7  // ENT -> (confirm) -> cmd()
#define VIS_ITM_GROUP 8  // ENT -> enter sub menu, ESC -> back

// item flags
#define VIS_FL_RO      0x01 // read only: shown, not edited
#define VIS_FL_CONFIRM 0x02 // CMD: ask "ENT - yes / ESC - no" before cmd()

#define VIS_KB_UP  1
#define VIS_KB_DN  2
#define VIS_KB_ENT 3
#define VIS_KB_ESC 4

struct vis_menu_s;
struct vis_group_s;

// check of new value before save: return 0 - ok, else text of error (shown, value stays in edit)
// raw - edited value: for VIS_ITM_F raw = value * 10^dp (see vis_raw_to_float)
typedef const char* (*vis_check_t)(const struct vis_menu_s* itm, int32_t raw);

// command: return 0 or text of result message
typedef const char* (*vis_cmd_t)(void);

typedef struct vis_menu_s {
  const char* caption;
  void* value;

  int32_t min;      // raw units (VIS_ITM_F: value * 10^dp)
  int32_t max;

  uint8_t typ;      // VIS_ITM_xxx
  uint8_t dp;       // decimal point: 0-1/1, 1-1/10, 2-1/100, 3-1/1000 (any numeric type)
  uint8_t fast_inc; // step on key hold (0 - step 1)
  uint8_t flags;    // VIS_FL_xxx

  const char* const* list;         // VIS_ITM_LIST: text for each value (index = value), max+1 strings
  const struct vis_group_s* group; // VIS_ITM_GROUP
  vis_cmd_t cmd;                   // VIS_ITM_CMD
  vis_check_t check;               // 0 - no check
} vis_menu_t;

typedef struct vis_group_s {
  const char* caption;
  const vis_menu_t* items;
  uint8_t size;
} vis_group_t;

//---------------------------------------------------------------------------
// table helpers
// VIS_PTR checks size of variable at compile time (wrong type -> error "negative array size")
#define VIS_SZCHK(var, n) (0 * sizeof(char[(sizeof(var) == (n)) ? 1 : -1]))
#define VIS_PTR(var, n) ((void*) (&(var) + VIS_SZCHK(var, n)))
#define VIS_ARR_MAX(arr) ((int32_t) (sizeof(arr) / sizeof((arr)[0])) - 1)
#define VIS_GRP(cap, items) {cap, items, (uint8_t) (sizeof(items) / sizeof((items)[0]))}

#define VIS_ITEM(cap, ptr, typ, mn, mx, dp, fast, fl, list, grp, cmd, chk) {cap, ptr, mn, mx, typ, dp, fast, fl, list, grp, cmd, chk}

#define VIS_I8(cap, var, mn, mx, dp, fast, chk)  VIS_ITEM(cap, VIS_PTR(var, 1), VIS_ITM_I8,  mn, mx, dp, fast, 0, 0, 0, 0, chk)
#define VIS_U8(cap, var, mn, mx, dp, fast, chk)  VIS_ITEM(cap, VIS_PTR(var, 1), VIS_ITM_U8,  mn, mx, dp, fast, 0, 0, 0, 0, chk)
#define VIS_I16(cap, var, mn, mx, dp, fast, chk) VIS_ITEM(cap, VIS_PTR(var, 2), VIS_ITM_I16, mn, mx, dp, fast, 0, 0, 0, 0, chk)
#define VIS_U16(cap, var, mn, mx, dp, fast, chk) VIS_ITEM(cap, VIS_PTR(var, 2), VIS_ITM_U16, mn, mx, dp, fast, 0, 0, 0, 0, chk)
#define VIS_I32(cap, var, mn, mx, dp, fast, chk) VIS_ITEM(cap, VIS_PTR(var, 4), VIS_ITM_I32, mn, mx, dp, fast, 0, 0, 0, 0, chk)
#define VIS_F(cap, var, mn, mx, dp, fast, chk)   VIS_ITEM(cap, VIS_PTR(var, 4), VIS_ITM_F,   mn, mx, dp, fast, 0, 0, 0, 0, chk)
#define VIS_LIST(cap, var, names, chk)           VIS_ITEM(cap, VIS_PTR(var, 1), VIS_ITM_LIST, 0, VIS_ARR_MAX(names), 0, 0, 0, names, 0, 0, chk)

#define VIS_RO_U16(cap, var, dp)     VIS_ITEM(cap, VIS_PTR(var, 2), VIS_ITM_U16, 0, 0, dp, 0, VIS_FL_RO, 0, 0, 0, 0)
#define VIS_RO_I32(cap, var, dp)     VIS_ITEM(cap, VIS_PTR(var, 4), VIS_ITM_I32, 0, 0, dp, 0, VIS_FL_RO, 0, 0, 0, 0)
#define VIS_RO_F(cap, var, dp)       VIS_ITEM(cap, VIS_PTR(var, 4), VIS_ITM_F,   0, 0, dp, 0, VIS_FL_RO, 0, 0, 0, 0)
#define VIS_RO_LIST(cap, var, names) VIS_ITEM(cap, VIS_PTR(var, 1), VIS_ITM_LIST, 0, VIS_ARR_MAX(names), 0, 0, VIS_FL_RO, names, 0, 0, 0)

#define VIS_GROUP(cap, grp)         VIS_ITEM(cap, 0, VIS_ITM_GROUP, 0, 0, 0, 0, 0, 0, &(grp), 0, 0)
#define VIS_CMD(cap, fn, confirm)   VIS_ITEM(cap, 0, VIS_ITM_CMD, 0, 0, 0, 0, (confirm) ? VIS_FL_CONFIRM : 0, 0, 0, fn, 0)

//---------------------------------------------------------------------------
void vis_init(I2C_TypeDef* port, const vis_group_t* root, fptr h_wk, fptr h_fl, fptr save_proc);
void vis_set_key(uint8_t cod, uint8_t click);
void vis_set_menu_en(uint8_t en);

uint8_t vis_in_menu(void);           // 1 - menu is shown
void vis_set_fail(uint8_t on);       // 1 - show fail screen (h_fl) instead of work screen
uint8_t vis_get_key(void);           // key of current frame, for h_wk / h_fl (0 - none)
uint8_t vis_get_key_click(void);     // 1 - autorepeat of held key
void vis_message(const char* msg, uint16_t time_ms); // popup over any screen, '\n' - second line
float vis_raw_to_float(const vis_menu_t* itm, int32_t raw);
void vis_put_str_inv(const char* str, int16_t x, int16_t y); // text on filled box (as edited value)

//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_VIS_H
