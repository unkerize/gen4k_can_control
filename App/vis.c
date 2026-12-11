//---------------------------------------------------------------------------
#include "system.h"
#include <stdio.h>
#include <string.h>
#include "vis.h"
#include "i2c.h"
#include "ssd1306.h"
//---------------------------------------------------------------------------
#define VIS_I2C_DEV_ADDR (0x3C) // (0x3C << 1)//0x68
#define VIS_I2C_DEV_CLK (I2C_FSCL_400KHZ)//(I2C_FSCL_400KHZ)

// screen 128x64, font 7x16 + 1 space -> 16 chars x 4 rows
#define VIS_CHARS 16
#define VIS_CHAR_W 8
#define VIS_ROW0 0
#define VIS_ROW_VAL 20
#define VIS_ROW3 48

#define VIS_MODE_WORK 0
#define VIS_MODE_MENU 1

#define VIS_ST_BROWSE  0
#define VIS_ST_EDIT    1
#define VIS_ST_CONFIRM 2

i2c_t vis_i2c;

static fptr vis_proc_work;
static fptr vis_proc_fail;
static fptr vis_proc_save;

static const vis_group_t* vis_root;
static const vis_group_t* vis_grp[VIS_DEPTH];
static uint8_t vis_pos[VIS_DEPTH];
static uint8_t vis_depth;

static uint8_t vis_mode;
static uint8_t vis_state;
static uint8_t vis_menu_en;
static uint8_t vis_fail;

static uint8_t vis_key;
static uint8_t vis_key_click;
static uint8_t vis_frame_key;
static uint8_t vis_frame_click;

static int32_t vis_edit_raw;
static int32_t vis_edit_orig;

static const char* vis_msg;
static uint16_t vis_msg_cnt;
static uint32_t vis_idle_cnt;

//---------------------------------------------------------------------------
static int32_t vis_pow10(uint8_t dp)
{
  int32_t d = 1;
  while (dp--) d *= 10;
  return d;
}

float vis_raw_to_float(const vis_menu_t* itm, int32_t raw)
{
  return (float) raw / (float) vis_pow10(itm->dp);
}

static const vis_menu_t* vis_cur(void)
{
  return &vis_grp[vis_depth]->items[vis_pos[vis_depth]];
}

static uint8_t vis_is_value(const vis_menu_t* m)
{
  return (m->typ != VIS_ITM_CMD) && (m->typ != VIS_ITM_GROUP) && (m->value != 0);
}

static int32_t vis_read_raw(const vis_menu_t* m)
{
  float f;

  switch (m->typ) {
    case VIS_ITM_I8:   return *((int8_t*) m->value);
    case VIS_ITM_U8:
    case VIS_ITM_LIST: return *((uint8_t*) m->value);
    case VIS_ITM_I16:  return *((int16_t*) m->value);
    case VIS_ITM_U16:  return *((uint16_t*) m->value);
    case VIS_ITM_I32:  return *((int32_t*) m->value);
    case VIS_ITM_F: {
      f = *((float*) m->value);
      if (f != f) return m->min; // NaN (bad flash)
      f = f * (float) vis_pow10(m->dp);
      if (f > 2.0e9f) return 2000000000;
      if (f < -2.0e9f) return -2000000000;
      return (int32_t) ((f >= 0.0f) ? (f + 0.5f) : (f - 0.5f));
    }
  }
  return 0;
}

static void vis_write_raw(const vis_menu_t* m, int32_t raw)
{
  switch (m->typ) {
    case VIS_ITM_I8:   *((int8_t*) m->value) = (int8_t) raw; break;
    case VIS_ITM_U8:
    case VIS_ITM_LIST: *((uint8_t*) m->value) = (uint8_t) raw; break;
    case VIS_ITM_I16:  *((int16_t*) m->value) = (int16_t) raw; break;
    case VIS_ITM_U16:  *((uint16_t*) m->value) = (uint16_t) raw; break;
    case VIS_ITM_I32:  *((int32_t*) m->value) = raw; break;
    case VIS_ITM_F:    *((float*) m->value) = vis_raw_to_float(m, raw); break;
  }
}

static void vis_fmt_raw(char* s, const vis_menu_t* m, int32_t raw)
{
  int32_t d;
  int32_t a;

  if (m->typ == VIS_ITM_LIST)
  {
    if ( m->list && (raw >= m->min) && (raw <= m->max) ) snprintf(s, VIS_CHARS + 1, "%s", m->list[raw]);
    else sprintf(s, "%ld ?", (long) raw);
    return;
  }

  if (m->dp == 0) { sprintf(s, "%ld", (long) raw); return; }

  d = vis_pow10(m->dp);
  a = (raw < 0) ? -raw : raw;
  sprintf(s, "%s%ld.%0*ld", (raw < 0) ? "-" : "", (long) (a / d), (int) m->dp, (long) (a % d));
}

static void vis_put_str(const char* str, int16_t x, int16_t y, uint8_t max_chars)
{
  char s[VIS_CHARS + 1];
  uint8_t i;

  for (i = 0; (i < max_chars) && (i < VIS_CHARS) && str[i]; i++) s[i] = str[i];
  s[i] = 0;
  oled_put_str_xy(s, x, y);
}

void vis_put_str_inv(const char* str, int16_t x, int16_t y)
{
  uint8_t n;

  n = strlen(str);
  if (n > VIS_CHARS - 1) n = VIS_CHARS - 1;
  ssd1306_FillRectangle(x - 2, y - 1, x + n * VIS_CHAR_W, y + 16);
  {
    char s[VIS_CHARS + 1];
    memcpy(s, str, n);
    s[n] = 0;
    oled_put_str_xy_inv(s, x, y);
  }
}

//---------------------------------------------------------------------------
void vis_message(const char* msg, uint16_t time_ms)
{
  vis_msg = msg;
  vis_msg_cnt = (uint32_t) time_ms * VIS_FRAME_HZ / 1000;
  if (vis_msg_cnt == 0) vis_msg_cnt = 1;
}

static void vis_show_message(void)
{
  const char* p;
  uint8_t n;

  ssd1306_DrawRectangle(0, 8, 127, 55);

  p = vis_msg;
  for (n = 0; p[n] && (p[n] != '\n') && (n < VIS_CHARS - 1); n++) {};
  {
    char s[VIS_CHARS + 1];
    memcpy(s, p, n);
    s[n] = 0;
    oled_put_str_xy(s, 4, 14);
  }

  p += n;
  if (*p == '\n') p++;
  if (*p) vis_put_str(p, 4, 32, VIS_CHARS - 1);
}

//---------------------------------------------------------------------------
static void vis_show_item(void)
{
  const vis_menu_t* m;
  char s[24];
  uint8_t n;

  m = vis_cur();

  vis_put_str(m->caption, 0, VIS_ROW0, VIS_CHARS);

  if (vis_state == VIS_ST_CONFIRM)
  {
    oled_put_str_xy("ENT - yes", 8, 16);
    oled_put_str_xy("ESC - no", 8, 32);
    return;
  }

  switch (m->typ) {
    case VIS_ITM_GROUP: {
      s[0] = 0x1a; s[1] = 0;
      oled_put_str_xy(s, 8, VIS_ROW_VAL);
      break;
    }
    case VIS_ITM_CMD: {
      oled_put_str_xy("ENT - run", 8, VIS_ROW_VAL);
      break;
    }
    default: {
      if (vis_state == VIS_ST_EDIT)
      {
        vis_fmt_raw(s, m, vis_edit_raw);
        vis_put_str_inv(s, 8, VIS_ROW_VAL);
      } else
      {
        vis_fmt_raw(s, m, vis_read_raw(m));
        vis_put_str(s, 8, VIS_ROW_VAL, VIS_CHARS - 1);
      }
      break;
    }
  }

  oled_line(0, VIS_ROW3 - 3, 127, VIS_ROW3 - 3);
  sprintf(s, "%u/%u", (unsigned) (vis_pos[vis_depth] + 1), (unsigned) vis_grp[vis_depth]->size);
  n = strlen(s);
  oled_put_str_xy(s, 128 - n * VIS_CHAR_W, VIS_ROW3);
  if (vis_grp[vis_depth]->caption && (n < VIS_CHARS - 1)) vis_put_str(vis_grp[vis_depth]->caption, 0, VIS_ROW3, VIS_CHARS - 1 - n);
}

static void vis_step(int8_t dir, uint8_t fast)
{
  const vis_menu_t* m;
  int32_t inc;

  m = vis_cur();
  inc = (fast && m->fast_inc) ? m->fast_inc : 1;

  if ( (m->typ == VIS_ITM_LIST) && (fast == 0) )
  {
    if (dir > 0) vis_edit_raw = (vis_edit_raw >= m->max) ? m->min : vis_edit_raw + 1;
    else vis_edit_raw = (vis_edit_raw <= m->min) ? m->max : vis_edit_raw - 1;
    return;
  }

  if (dir > 0) vis_edit_raw = (vis_edit_raw + inc <= m->max) ? vis_edit_raw + inc : m->max;
  else vis_edit_raw = (vis_edit_raw - inc >= m->min) ? vis_edit_raw - inc : m->min;
}

static void vis_exit_menu(void)
{
  vis_state = VIS_ST_BROWSE;
  vis_mode = VIS_MODE_WORK;
}

static void vis_key_browse(uint8_t key, uint8_t click)
{
  const vis_menu_t* m;
  uint8_t size;
  const char* res;

  m = vis_cur();
  size = vis_grp[vis_depth]->size;

  switch (key) {
    case VIS_KB_UP: {
      if (vis_pos[vis_depth] > 0) vis_pos[vis_depth]--;
      break;
    }
    case VIS_KB_DN: {
      if (vis_pos[vis_depth] < size - 1) vis_pos[vis_depth]++;
      break;
    }
    case VIS_KB_ESC: {
      if (vis_depth) vis_depth--;
      else vis_exit_menu();
      break;
    }
    case VIS_KB_ENT: {
      if (m->typ == VIS_ITM_GROUP)
      {
        if ( m->group && m->group->size && (vis_depth < VIS_DEPTH - 1) )
        {
          vis_depth++;
          vis_grp[vis_depth] = m->group;
          vis_pos[vis_depth] = 0;
        }
        break;
      }
      if (m->typ == VIS_ITM_CMD)
      {
        if (m->flags & VIS_FL_CONFIRM) { vis_state = VIS_ST_CONFIRM; break; }
        if (m->cmd)
        {
          res = m->cmd();
          if (res) vis_message(res, VIS_MSG_MS);
        }
        break;
      }
      if ( vis_is_value(m) && ((m->flags & VIS_FL_RO) == 0) )
      {
        vis_edit_orig = vis_read_raw(m);
        vis_edit_raw = vis_edit_orig;
        if (vis_edit_raw < m->min) vis_edit_raw = m->min;
        if (vis_edit_raw > m->max) vis_edit_raw = m->max;
        vis_state = VIS_ST_EDIT;
      }
      break;
    }
  }
}

static void vis_key_edit(uint8_t key, uint8_t click)
{
  const vis_menu_t* m;
  const char* res;

  m = vis_cur();

  switch (key) {
    case VIS_KB_UP:  vis_step(1, click); break;
    case VIS_KB_DN:  vis_step(-1, click); break;
    case VIS_KB_ESC: vis_state = VIS_ST_BROWSE; break;
    case VIS_KB_ENT: {
      if (vis_edit_raw == vis_edit_orig) { vis_state = VIS_ST_BROWSE; break; }
      if (m->check)
      {
        res = m->check(m, vis_edit_raw);
        if (res) { vis_message(res, VIS_MSG_MS); break; }
      }
      vis_write_raw(m, vis_edit_raw);
      vis_state = VIS_ST_BROWSE;
      if (vis_proc_save) vis_proc_save();
      break;
    }
  }
}

static void vis_key_confirm(uint8_t key)
{
  const vis_menu_t* m;
  const char* res;

  m = vis_cur();

  if (key == VIS_KB_ESC) vis_state = VIS_ST_BROWSE;
  if (key == VIS_KB_ENT)
  {
    vis_state = VIS_ST_BROWSE;
    if (m->cmd)
    {
      res = m->cmd();
      if (res) vis_message(res, VIS_MSG_MS);
    }
  }
}

static void vis_proc_menu(uint8_t key, uint8_t click)
{
  if (key)
  {
    if (vis_state == VIS_ST_BROWSE) vis_key_browse(key, click);
    else if (vis_state == VIS_ST_EDIT) vis_key_edit(key, click);
    else vis_key_confirm(key);
  }

  if (vis_mode == VIS_MODE_MENU) vis_show_item();
}

//---------------------------------------------------------------------------
static void vis_draw(void);

// 100 Hz task -> draw at VIS_FRAME_HZ (50 Hz), then request of display refresh
void vis_output(uint32_t tag)
{
  static uint8_t div;

  if (++div < (100 / VIS_FRAME_HZ)) return;
  div = 0;

  vis_draw();
  oled_refresh_start();
}

static void vis_draw(void)
{
  uint8_t key;
  uint8_t click;

  key = vis_key;
  click = vis_key_click;
  vis_key = 0;

  oled_clr_scr();

  if (key) vis_idle_cnt = 0;
  else if (vis_idle_cnt < 0xffffffff) vis_idle_cnt++;

  if (vis_mode == VIS_MODE_MENU)
  {
    if (vis_menu_en == 0) vis_exit_menu(); // edited value is not saved
#if VIS_TIMEOUT_S
    if (vis_idle_cnt >= (uint32_t) VIS_TIMEOUT_S * VIS_FRAME_HZ) vis_exit_menu();
#endif
  }

  if (vis_msg_cnt)
  {
    vis_msg_cnt--;
    if (key) { vis_msg_cnt = 0; key = 0; } // key closes message
    if (vis_msg_cnt) { vis_show_message(); return; }
  }

  vis_frame_key = 0;
  vis_frame_click = 0;

  if (vis_mode == VIS_MODE_WORK)
  {
    if ( (key == VIS_KB_ESC) && vis_menu_en && vis_root && vis_root->size ) // menu is entered from fail screen too
    {
      vis_mode = VIS_MODE_MENU;
      vis_state = VIS_ST_BROWSE;
      vis_show_item();
      return;
    }

    vis_frame_key = key;
    vis_frame_click = click;

    if (vis_fail) { if (vis_proc_fail) vis_proc_fail(); }
    else if (vis_proc_work) vis_proc_work();

    vis_frame_key = 0;
    return;
  }

  vis_proc_menu(key, click);
}


void vis_init(I2C_TypeDef* port, const vis_group_t* root, fptr h_wk, fptr h_fl, fptr save_proc)
{
  vis_proc_work = h_wk;
  vis_proc_fail = h_fl;
  vis_proc_save = save_proc;

  vis_root = root;
  vis_grp[0] = root;
  vis_pos[0] = 0;
  vis_depth = 0;
  vis_mode = VIS_MODE_WORK;
  vis_state = VIS_ST_BROWSE;

  // i2c_perif
  vis_i2c.port = port;
  vis_i2c.options = (I2C_CFG_INT_DRIVE*0) | (I2C_CFG_DMA_DRIVE*1);
  vis_i2c.tx_handler = 0;
  vis_i2c.addr = VIS_I2C_DEV_ADDR;
  vis_i2c.scl_freq = VIS_I2C_DEV_CLK;
#ifdef VIS_I2C_SCL_PORT
  vis_i2c.scl_port = VIS_I2C_SCL_PORT;
  vis_i2c.scl_pin  = VIS_I2C_SCL_PIN;
  vis_i2c.sda_port = VIS_I2C_SDA_PORT;
  vis_i2c.sda_pin  = VIS_I2C_SDA_PIN;
#endif
  i2c_init(&vis_i2c);

  oled_init(&vis_i2c, 0, 0); // frame is sent on request (oled_refresh_start after each draw)
  oled_set_font((oled_font_t*) &oled_font_7x16);

  st_add_task(oled_refresh, SYS_STF_RING);

  st_add_task(vis_output, SYS_STF_100Hz);

  oled_refresh_start();
}

void vis_set_key(uint8_t cod, uint8_t click)
{
  if (cod == 0) return; // release: keep not processed press (key is consumed by frame)
  vis_key = cod;
  vis_key_click = click;
}

void vis_set_menu_en(uint8_t en)
{
  vis_menu_en = en;
}

uint8_t vis_in_menu(void)
{
  return vis_mode == VIS_MODE_MENU;
}

void vis_set_fail(uint8_t on)
{
  vis_fail = on;
}

uint8_t vis_get_key(void)
{
  return vis_frame_key;
}

uint8_t vis_get_key_click(void)
{
  return vis_frame_click;
}

//---------------------------------------------------------------------------
