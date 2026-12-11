
#ifndef _HK_SSD1306_H
#define _HK_SSD1306_H

#ifdef __cplusplus
 extern "C" {
#endif

#include "system.h"
#include <stddef.h>
#include <stdint.h>


#include "ssd1306_conf.h"
#include "i2c.h"

#define OLED_CFG_CONT (1<<0)

#ifdef SSD1306_X_OFFSET
#define SSD1306_X_OFFSET_LOWER (SSD1306_X_OFFSET & 0x0F)
#define SSD1306_X_OFFSET_UPPER ((SSD1306_X_OFFSET >> 4) & 0x07)
#else
#define SSD1306_X_OFFSET_LOWER 0
#define SSD1306_X_OFFSET_UPPER 0
#endif

#define SSD1306_I2C_ADDR        (0x3C << 1)

#define SSD1306_HEIGHT          64

#define SSD1306_WIDTH           128

#define SSD1306_BUFFER_SIZE   (SSD1306_WIDTH * SSD1306_HEIGHT / 8)


typedef struct {
    uint8_t x;
    uint8_t y;
} SSD1306_VERTEX;


typedef struct {
  const uint8_t* font;
  uint8_t xsize;
  uint8_t ysize;
  uint8_t space;
  uint8_t hfactor;
} oled_font_t;

typedef struct {
  oled_font_t* font;
  fptr refresh_handler;

  i2c_t* i2c;

  int16_t cursor_x;
  int16_t cursor_y;

  uint32_t xfer_start;   // us, start of current I2C transfer
  uint32_t wait_start;   // us, start of pause after error
  uint32_t reinit_start; // us, last init list sending
  uint16_t recover_cnt;  // number of I2C error recoveries

  uint8_t state;
  uint8_t page;
  uint8_t cfg;
  uint8_t contrast;
  uint8_t display_on;
  uint8_t xfer_active;
  uint8_t init_full;
  uint8_t cfg_req;
  uint8_t frame_req;
} oled_t;

#ifdef OLED_FONT_5x8_USE
extern const oled_font_t oled_font_5x8;
#endif

#ifdef OLED_FONT_7x8_USE
extern const oled_font_t oled_font_7x8;
#endif

#ifdef OLED_FONT_7x16_USE
extern const oled_font_t oled_font_7x16;
#endif


void ssd1306_DrawArc(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep);
void ssd1306_DrawArcWithRadiusLine(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep);
void ssd1306_DrawCircle(uint8_t par_x, uint8_t par_y, uint8_t par_r);
void ssd1306_FillCircle(uint8_t par_x,uint8_t par_y,uint8_t par_r);
void ssd1306_Polyline(const SSD1306_VERTEX *par_vertex, uint16_t par_size);
void ssd1306_DrawRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void ssd1306_FillRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);


void ssd1306_DrawBitmap(uint8_t x, uint8_t y, const unsigned char* bitmap, uint8_t w, uint8_t h);
void oled_set_contrast(const uint8_t value);
void ssd1306_Vector(int16_t x, int16_t y, int16_t angle, int16_t radius);
void ssd1306_Vector_End(int16_t cx, int16_t cy, int16_t angle, int16_t radius, uint8_t len_frac);
void ssd1306_Out_Text(int16_t cx, int16_t cy, char* str);

void oled_refresh_start(void);    // request of frame refresh
uint8_t oled_refresh_active(void); // 1 - transfer in progress
uint16_t oled_get_recover_cnt(void); // I2C error recoveries
void oled_put_pixel(int16_t x, int16_t y);
void oled_put_char(char ch);
void oled_set_font(oled_font_t* font);
void oled_set_cursor(int16_t x, int16_t y);
void oled_put_str(char* str);
void oled_put_str_xy(char* str, int16_t x, int16_t y);

void oled_set_display_on(uint8_t on);

void oled_clr_scr(void);
void oled_refresh(uint32_t tag);

void oled_init(i2c_t* inst, uint8_t cfg, fptr refresh_handler);
void oled_line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void oled_put_str_xy_inv(char* str, int16_t x, int16_t y);


#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _HK_SSD1306_H
