#include "ssd1306.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>  // For memcpy
#include "i2c.h"

// refresh state machine (oled_refresh, ring task, non blocking, DMA)
#define OLED_ST_SLEEP 0 // wait frame request
#define OLED_ST_INIT  1 // send init list (one transaction)
#define OLED_ST_CFG   2 // send contrast + display on/off
#define OLED_ST_WIN   3 // send address window (page address in page mode)
#define OLED_ST_DATA  4 // send frame (page in page mode)
#define OLED_ST_NEXT  5 // frame done
#define OLED_ST_WAIT  6 // pause after I2C error, then full init

#ifndef OLED_CONTRAST
#define OLED_CONTRAST 0xFF
#endif

#define OLED_XFER_TIMEOUT_US 100000  // one transfer max time (frame ~25 ms at 400 kHz)
#define OLED_RETRY_US        500000  // pause after error before re-init
#define OLED_REINIT_US       5000000 // periodic resend of init list (noise / ESD recovery)

#define OLED_PAGES (SSD1306_HEIGHT / 8)

static oled_t oled;
static uint8_t oled_buf[SSD1306_BUFFER_SIZE];
#ifdef SSD1306_PAGE_MODE
static uint8_t lcd_dma_buf[SSD1306_WIDTH + 1];
#else
static uint8_t lcd_dma_buf[SSD1306_BUFFER_SIZE + 1]; // copy of frame: drawing does not disturb DMA
#endif

#if (SSD1306_HEIGHT != 32) && (SSD1306_HEIGHT != 64)
#error "Only 32 or 64 lines of height are supported!"
#endif

//---------------------------------------------------------------------------
static uint16_t oled_build_init(uint8_t full)
{
  uint8_t* p;

  p = lcd_dma_buf;
  *p++ = 0x00;                 // control byte: command stream
  if (full) *p++ = 0xAE;       // display off (only at first init / after error)

#ifdef SSD1306_PAGE_MODE
  *p++ = 0x20; *p++ = 0x02;    // page addressing mode
#else
  *p++ = 0x20; *p++ = 0x00;    // horizontal addressing mode
#endif

#ifdef SSD1306_MIRROR_VERT
  *p++ = 0xC0;                 // mirror vertically
#else
  *p++ = 0xC8;                 // COM output scan direction
#endif

  *p++ = 0x40;                 // start line 0
  *p++ = 0x81; *p++ = oled.contrast; // contrast

#ifdef SSD1306_MIRROR_HORIZ
  *p++ = 0xA0;                 // mirror horizontally
#else
  *p++ = 0xA1;                 // segment re-map 0 to 127
#endif

#ifdef SSD1306_INVERSE_COLOR
  *p++ = 0xA7;                 // inverse color
#else
  *p++ = 0xA6;                 // normal color
#endif

  *p++ = 0xA8; *p++ = SSD1306_HEIGHT - 1; // multiplex ratio
  *p++ = 0xA4;                 // output follows RAM
  *p++ = 0xD3; *p++ = 0x00;    // display offset
  *p++ = 0xD5; *p++ = 0xF0;    // clock divide / oscillator
  *p++ = 0xD9; *p++ = 0x22;    // pre-charge period
#if (SSD1306_HEIGHT == 32)
  *p++ = 0xDA; *p++ = 0x02;    // COM pins
#else
  *p++ = 0xDA; *p++ = 0x12;
#endif
  *p++ = 0xDB; *p++ = 0x20;    // VCOMH 0.77 Vcc
  *p++ = 0x8D; *p++ = 0x14;    // charge pump on
  *p++ = oled.display_on ? 0xAF : 0xAE;

  return (uint16_t) (p - lcd_dma_buf);
}

static void oled_xfer(uint16_t size)
{
  oled.xfer_start = tick_get_count();
  oled.xfer_active = 1;
  i2c_write_block(oled.i2c, lcd_dma_buf, size);
}

static void oled_fault(void)
{
  oled.xfer_active = 0;
  i2c_bus_recover(oled.i2c); // includes i2c_reset
  if (oled.recover_cnt < 0xffff) oled.recover_cnt++;
  oled.page = 0;
  oled.wait_start = tick_get_count();
  oled.state = OLED_ST_WAIT;
}

// what to do after a frame (or init): periodic re-init, config, next frame or sleep
static void oled_next_state(uint32_t now)
{
  oled.page = 0;

  if ( (now - oled.reinit_start) > OLED_REINIT_US ) { oled.state = OLED_ST_INIT; return; }
  if (oled.cfg_req) { oled.state = OLED_ST_CFG; return; }
  if ( (oled.cfg & OLED_CFG_CONT) || oled.frame_req )
  {
    oled.frame_req = 0;
    oled.state = OLED_ST_WIN;
    return;
  }
  oled.state = OLED_ST_SLEEP;
}

//---------------------------------------------------------------------------
void oled_init(i2c_t* inst, uint8_t cfg, fptr refresh_handler)
{
  oled.i2c = inst;
  oled.cfg = cfg;
  oled.refresh_handler = refresh_handler;
  oled.contrast = OLED_CONTRAST;
  oled.display_on = 1;

  oled_clr_scr();
  oled.cursor_x = 0;
  oled.cursor_y = 0;

  tick_delay_us(100*1000); // display power up

  oled.xfer_active = 0;
  oled.init_full = 1;
  oled.cfg_req = 0;
  oled.frame_req = 1;
  oled.page = 0;
  oled.state = OLED_ST_INIT; // init list is sent by oled_refresh
}

void oled_clr_scr(void)
{
  memset(oled_buf, 0x00, sizeof(oled_buf));
}

void oled_refresh(uint32_t tag)
{
  uint32_t now;
  uint8_t* p;

  now = tick_get_count();

  if (oled.xfer_active)
  {
    if (i2c_busy(oled.i2c))
    {
      if ( (now - oled.xfer_start) > OLED_XFER_TIMEOUT_US ) oled_fault();
      return;
    }
    oled.xfer_active = 0;
    if (oled.i2c->error) { oled_fault(); return; } // NACK / bus error
  }

  switch (oled.state) {
    case OLED_ST_SLEEP: {
      if (oled.frame_req || oled.cfg_req) oled_next_state(now);
      break;
    }

    case OLED_ST_WAIT: {
      if ( (now - oled.wait_start) < OLED_RETRY_US ) break;
      oled.init_full = 1;
      oled.frame_req = 1;
      oled.state = OLED_ST_INIT;
      break;
    }

    case OLED_ST_INIT: {
      oled_xfer(oled_build_init(oled.init_full));
      oled.init_full = 0;
      oled.cfg_req = 0;
      oled.reinit_start = now;
      oled.page = 0;
      oled.state = OLED_ST_WIN;
      break;
    }

    case OLED_ST_CFG: {
      p = lcd_dma_buf;
      *p++ = 0x00;
      *p++ = 0x81; *p++ = oled.contrast;
      *p++ = oled.display_on ? 0xAF : 0xAE;
      oled.cfg_req = 0;
      oled_xfer(4);
      oled.state = OLED_ST_WIN;
      break;
    }

    case OLED_ST_WIN: {
      p = lcd_dma_buf;
      *p++ = 0x00;
#ifdef SSD1306_PAGE_MODE
      *p++ = 0xB0 + oled.page;
      *p++ = 0x00 + SSD1306_X_OFFSET_LOWER;
      *p++ = 0x10 + SSD1306_X_OFFSET_UPPER;
      oled_xfer(4);
#else
      *p++ = 0x21; *p++ = 0; *p++ = SSD1306_WIDTH - 1; // column window
      *p++ = 0x22; *p++ = 0; *p++ = OLED_PAGES - 1;     // page window
      oled_xfer(7);
#endif
      oled.state = OLED_ST_DATA;
      break;
    }

    case OLED_ST_DATA: {
      lcd_dma_buf[0] = 0x40; // control byte: data stream
#ifdef SSD1306_PAGE_MODE
      memcpy(&lcd_dma_buf[1], &oled_buf[SSD1306_WIDTH * oled.page], SSD1306_WIDTH);
      oled_xfer(SSD1306_WIDTH + 1);
#else
      memcpy(&lcd_dma_buf[1], oled_buf, SSD1306_BUFFER_SIZE);
      oled_xfer(SSD1306_BUFFER_SIZE + 1);
#endif
      oled.state = OLED_ST_NEXT;
      break;
    }

    case OLED_ST_NEXT: {
#ifdef SSD1306_PAGE_MODE
      oled.page++;
      if (oled.page < OLED_PAGES) { oled.state = OLED_ST_WIN; break; }
#endif
      if (oled.refresh_handler) oled.refresh_handler();
      oled_next_state(now);
      break;
    }

    default: {
      oled.state = OLED_ST_SLEEP;
      break;
    }
  }
}

// request of one frame (frame buffer -> display); in OLED_CFG_CONT mode display is refreshed all the time
void oled_refresh_start(void)
{
  oled.frame_req = 1;
}

uint8_t oled_refresh_active(void)
{
  return (oled.state != OLED_ST_SLEEP) || oled.xfer_active;
}

uint16_t oled_get_recover_cnt(void)
{
  return oled.recover_cnt;
}


void oled_put_pixel(int16_t x, int16_t y)
{
  oled_buf[x + ( (y & 0xfff8) << 4)] |= 1 << (y & 7);
}


/* Draw line by Bresenhem's algorithm */
void oled_line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)
{
  int32_t deltaX = abs(x2 - x1);
  int32_t deltaY = abs(y2 - y1);
  int32_t signX = ((x1 < x2) ? 1 : -1);
  int32_t signY = ((y1 < y2) ? 1 : -1);
  int32_t error = deltaX - deltaY;
  int32_t error2;

  oled_put_pixel(x2, y2);

  while((x1 != x2) || (y1 != y2))
  {
    oled_put_pixel(x1, y1);
    error2 = error * 2;
    if(error2 > -deltaY)
    {
      error -= deltaY;
      x1 += signX;
    }

    if(error2 < deltaX)
    {
      error += deltaX;
      y1 += signY;
    }
  }
}

/* Draw polyline */
void ssd1306_Polyline(const SSD1306_VERTEX *par_vertex, uint16_t par_size) {
    uint16_t i;
    if(par_vertex == NULL) {
        return;
    }

    for(i = 1; i < par_size; i++) {
        oled_line(par_vertex[i - 1].x, par_vertex[i - 1].y, par_vertex[i].x, par_vertex[i].y);
    }

    return;
}

/* Convert Degrees to Radians */
static float ssd1306_DegToRad(float par_deg) {
    return par_deg * (3.14f / 180.0f);
}

/* Normalize degree to [0;360] */
static uint16_t ssd1306_NormalizeTo0_360(uint16_t par_deg) {
    uint16_t loc_angle;
    if(par_deg <= 360) {
        loc_angle = par_deg;
    } else {
        loc_angle = par_deg % 360;
        loc_angle = (loc_angle ? loc_angle : 360);
    }
    return loc_angle;
}

/*
 * DrawArc. Draw angle is beginning from 4 quart of trigonometric circle (3pi/2)
 * start_angle in degree
 * sweep in degree
 */
void ssd1306_DrawArc(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep) {
    static const uint8_t CIRCLE_APPROXIMATION_SEGMENTS = 36;//36;
    float approx_degree;
    uint32_t approx_segments;
    uint8_t xp1,xp2;
    uint8_t yp1,yp2;
    uint32_t count;
    uint32_t loc_sweep;
    float rad;

    loc_sweep = ssd1306_NormalizeTo0_360(sweep);

    count = (ssd1306_NormalizeTo0_360(start_angle) * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
    approx_segments = (loc_sweep * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
    approx_degree = loc_sweep / (float)approx_segments;
    while(count < approx_segments)
    {
        rad = ssd1306_DegToRad(count*approx_degree);
        xp1 = x + (int8_t)(sinf(rad)*radius);
        yp1 = y + (int8_t)(cosf(rad)*radius);
        count++;
        if(count != approx_segments) {
            rad = ssd1306_DegToRad(count*approx_degree);
        } else {
            rad = ssd1306_DegToRad(loc_sweep);
        }
        xp2 = x + (int8_t)(sinf(rad)*radius);
        yp2 = y + (int8_t)(cosf(rad)*radius);
        oled_line(xp1,yp1,xp2,yp2);
    }

    return;
}

/*
 * Draw arc with radius line
 * Angle is beginning from 4 quart of trigonometric circle (3pi/2)
 * start_angle: start angle in degree
 * sweep: finish angle in degree
 */
void ssd1306_DrawArcWithRadiusLine(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep) {
    const uint32_t CIRCLE_APPROXIMATION_SEGMENTS = 36;
    float approx_degree;
    uint32_t approx_segments;
    uint8_t xp1;
    uint8_t xp2 = 0;
    uint8_t yp1;
    uint8_t yp2 = 0;
    uint32_t count;
    uint32_t loc_sweep;
    float rad;

    loc_sweep = ssd1306_NormalizeTo0_360(sweep);

    count = (ssd1306_NormalizeTo0_360(start_angle) * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
    approx_segments = (loc_sweep * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
    approx_degree = loc_sweep / (float)approx_segments;

    rad = ssd1306_DegToRad(count*approx_degree);
    uint8_t first_point_x = x + (int8_t)(sinf(rad)*radius);
    uint8_t first_point_y = y + (int8_t)(cosf(rad)*radius);
    while (count < approx_segments) {
        rad = ssd1306_DegToRad(count*approx_degree);
        xp1 = x + (int8_t)(sinf(rad)*radius);
        yp1 = y + (int8_t)(cosf(rad)*radius);
        count++;
        if (count != approx_segments) {
            rad = ssd1306_DegToRad(count*approx_degree);
        } else {
            rad = ssd1306_DegToRad(loc_sweep);
        }
        xp2 = x + (int8_t)(sinf(rad)*radius);
        yp2 = y + (int8_t)(cosf(rad)*radius);
        oled_line(xp1,yp1,xp2,yp2);
    }

    // Radius line
    oled_line(x,y,first_point_x,first_point_y);
    oled_line(x,y,xp2,yp2);
    return;
}

/* Draw circle by Bresenhem's algorithm */
void ssd1306_DrawCircle(uint8_t par_x,uint8_t par_y,uint8_t par_r) {
    int32_t x = -par_r;
    int32_t y = 0;
    int32_t err = 2 - 2 * par_r;
    int32_t e2;

    if (par_x >= SSD1306_WIDTH || par_y >= SSD1306_HEIGHT) {
        return;
    }

    do {
        oled_put_pixel(par_x - x, par_y + y);
        oled_put_pixel(par_x + x, par_y + y);
        oled_put_pixel(par_x + x, par_y - y);
        oled_put_pixel(par_x - x, par_y - y);
        e2 = err;

        if (e2 <= y) {
            y++;
            err = err + (y * 2 + 1);
            if(-x == y && e2 <= x) {
                e2 = 0;
            }
        }

        if (e2 > x) {
            x++;
            err = err + (x * 2 + 1);
        }
    } while (x <= 0);

    return;
}

/* Draw filled circle. Pixel positions calculated using Bresenham's algorithm */
void ssd1306_FillCircle(uint8_t par_x,uint8_t par_y,uint8_t par_r) {
    int32_t x = -par_r;
    int32_t y = 0;
    int32_t err = 2 - 2 * par_r;
    int32_t e2;

    if (par_x >= SSD1306_WIDTH || par_y >= SSD1306_HEIGHT) {
        return;
    }

    do {
        for (uint8_t _y = (par_y + y); _y >= (par_y - y); _y--) {
            for (uint8_t _x = (par_x - x); _x >= (par_x + x); _x--) {
                oled_put_pixel(_x, _y);
            }
        }

        e2 = err;
        if (e2 <= y) {
            y++;
            err = err + (y * 2 + 1);
            if (-x == y && e2 <= x) {
                e2 = 0;
            }
        }

        if (e2 > x) {
            x++;
            err = err + (x * 2 + 1);
        }
    } while (x <= 0);

    return;
}

/* Draw a rectangle */
void ssd1306_DrawRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2) {
    oled_line(x1,y1,x2,y1);
    oled_line(x2,y1,x2,y2);
    oled_line(x2,y2,x1,y2);
    oled_line(x1,y2,x1,y1);

    return;
}

/* Draw a filled rectangle */
void ssd1306_FillRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2) {
    uint8_t x_start = ((x1<=x2) ? x1 : x2);
    uint8_t x_end   = ((x1<=x2) ? x2 : x1);
    uint8_t y_start = ((y1<=y2) ? y1 : y2);
    uint8_t y_end   = ((y1<=y2) ? y2 : y1);

    for (uint8_t y= y_start; (y<= y_end)&&(y<SSD1306_HEIGHT); y++) {
        for (uint8_t x= x_start; (x<= x_end)&&(x<SSD1306_WIDTH); x++) {
            oled_put_pixel(x, y);
        }
    }
    return;
}


/* Draw a bitmap */
void ssd1306_DrawBitmap(uint8_t x, uint8_t y, const unsigned char* bitmap, uint8_t w, uint8_t h) {
    int16_t byteWidth = (w + 7) / 8; // Bitmap scanline pad = whole byte
    uint8_t byte = 0;

    if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) {
        return;
    }

    for (uint8_t j = 0; j < h; j++, y++) {
        for (uint8_t i = 0; i < w; i++) {
            if (i & 7) {
                byte <<= 1;
            } else {
                byte = (*(const unsigned char *)(&bitmap[j * byteWidth + i / 8]));
            }

            if (byte & 0x80) {
                oled_put_pixel(x + i, y);
            }
        }
    }
    return;
}

// sent by oled_refresh at frame boundary (does not disturb DMA transfer)
void oled_set_contrast(const uint8_t value)
{
  oled.contrast = value;
  oled.cfg_req = 1;
}

void oled_set_display_on(uint8_t on)
{
  oled.display_on = on ? 1 : 0;
  oled.cfg_req = 1;
}



const int8_t sin_table[256] = {
  0, 3, 6, 9, 12, 16, 19, 22, 25, 28, 31, 34, 37, 40, 43, 46, 49, 52, 54,
  57, 60, 63, 65, 68, 71, 73, 76, 78, 81, 83, 85, 88, 90, 92, 94, 96, 98,
  100, 102, 104, 106, 107, 109, 111, 112, 114, 115, 116, 117, 119, 120,
  121, 122, 122, 123, 124, 125, 125, 126, 126, 126, 127, 127, 127, 127,
  127, 127, 127, 126, 126, 126, 125, 125, 124, 123, 122, 121, 121, 119,
  118, 117, 116, 115, 113, 112, 110, 109, 107, 105, 104, 102, 100, 98, 96,
  94, 92, 90, 87, 85, 83, 80, 78, 75, 73, 70, 68, 65, 62, 60, 57, 54, 51,
  48, 45, 42, 39, 36, 33, 30, 27, 24, 21, 18, 15, 12, 9, 6, 3, 0, -4, -7,
  -10, -13, -16, -19, -22, -25, -28, -31, -34, -37, -40, -43, -46, -49,
  -52, -55, -58, -60, -63, -66, -68, -71, -74, -76, -79, -81, -83, -86,
  -88, -90, -92, -94, -97, -99, -100, -102, -104, -106, -108, -109, -111,
  -112, -114, -115, -116, -118, -119, -120, -121, -122, -123, -123, -124,
  -125, -125, -126, -126, -126, -127, -127, -127, -127, -127, -127, -127,
  -126, -126, -126, -125, -124, -124, -123, -122, -121, -120, -119, -118,
  -117, -116, -114, -113, -112, -110, -109, -107, -105, -103, -102, -100,
  -98, -96, -94, -91, -89, -87, -85, -82, -80, -77, -75, -72, -70, -67,
  -65, -62, -59, -56, -54, -51, -48, -45, -42, -39, -36, -33, -30, -27,
  -24, -21, -18, -15, -12, -8, -5, -2
};

int8_t cosg(uint8_t angle)
{
  return sin_table[(angle + 64) & 0xff];
}

int8_t sing(uint8_t angle)
{
  return sin_table[angle];
}

void ssd1306_Vector(int16_t cx, int16_t cy, int16_t angle, int16_t radius)
{
  int32_t dx;
  int32_t dy;

  int32_t x;
  int32_t y;


  dx = (radius*cosg(angle) ) >> 7; /// 128;
  dy = (radius*sing(angle) ) >> 7; /// 128;

  x = cx + dx;
  y = cy + dy;

  oled_line(cx, SSD1306_HEIGHT - cy , x, SSD1306_HEIGHT - y);
}

void ssd1306_Vector_End(int16_t cx, int16_t cy, int16_t angle, int16_t radius, uint8_t len_frac)
{
  int32_t dx;
  int32_t dy;

  int32_t x1;
  int32_t y1;

  int32_t x2;
  int32_t y2;

  dx = (radius*cosg(angle) ) / 128;
  dy = (radius*sing(angle) ) / 128;

  x2 = cx + dx;
  y2 = cy + dy;

  x1 = x2 - ( (dx*len_frac) >> 8);
  y1 = y2 - ( (dy*len_frac) >> 8);

  oled_line(x1, SSD1306_HEIGHT - y1 , x2, SSD1306_HEIGHT - y2);
}




void ssd1306_DrawArc_(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep) {
    static const uint8_t CIRCLE_APPROXIMATION_SEGMENTS = 72;//36;
    float approx_degree;
    uint32_t approx_segments;
    uint8_t xp1,xp2;
    uint8_t yp1,yp2;
    uint32_t count;
    uint32_t loc_sweep;
    float rad;

    loc_sweep = ssd1306_NormalizeTo0_360(sweep);

    count = (ssd1306_NormalizeTo0_360(start_angle) * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
    approx_segments = (loc_sweep * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
    approx_degree = loc_sweep / (float)approx_segments;

    while(count < approx_segments)
    {
        rad = ssd1306_DegToRad(count*approx_degree);
        xp1 = x + (int8_t)(sinf(rad)*radius);
        yp1 = y + (int8_t)(cosf(rad)*radius);
        count++;
        if(count != approx_segments) {
            rad = ssd1306_DegToRad(count*approx_degree);
        } else {
            rad = ssd1306_DegToRad(loc_sweep);
        }
        xp2 = x + (int8_t)(sinf(rad)*radius);
        yp2 = y + (int8_t)(cosf(rad)*radius);
        oled_line(xp1,yp1,xp2,yp2);
    }

    return;
}




void oled_set_font(oled_font_t* font)
{
  oled.font = font;
}

void oled_put_char(char ch)
{
  uint8_t* pv;
  uint8_t* pf;
  uint8_t i;
  uint16_t yl;

  pf = (uint8_t*) &oled.font->font[ (ch << oled.font->hfactor) * oled.font->xsize];

  yl = oled.cursor_y & 7;

  if (yl)
  {
    pv = &oled_buf[oled.cursor_x + ( (oled.cursor_y & 0xfff8) << 4)];

    for (i = 0; i < oled.font->xsize; i++)
    {
      pv[i] |= pf[i] << yl;
      pv[i+SSD1306_WIDTH] |= pf[i] >> (8-yl);

      if (oled.font->hfactor)
      {
        pv[i+SSD1306_WIDTH]   |= pf[i+oled.font->xsize] << yl;
        pv[i+SSD1306_WIDTH*2] |= pf[i+oled.font->xsize] >> (8-yl);
      }
    }

  } else
  {
    pv = &oled_buf[oled.cursor_x + (oled.cursor_y << 4)];
    memcpy(pv, pf, oled.font->xsize);

    if (oled.font->hfactor)
    {
      pv = &oled_buf[oled.cursor_x + (oled.cursor_y << 4)+SSD1306_WIDTH];
      memcpy(pv, &pf[oled.font->xsize], oled.font->xsize);
    }
  }

  oled.cursor_x += oled.font->xsize + oled.font->space;
}

void oled_put_char_inv(char ch)
{
  uint8_t* pv;
  uint8_t* pf;
  uint8_t i;
  uint16_t yl;

  pf = (uint8_t*) &oled.font->font[ (ch << oled.font->hfactor) * oled.font->xsize];

  yl = oled.cursor_y & 7;

//  if (yl)
  {
    pv = &oled_buf[oled.cursor_x + ( (oled.cursor_y & 0xfff8) << 4)];

    for (i = 0; i < oled.font->xsize; i++)
    {
      pv[i] ^= (pf[i] << yl);
      pv[i+SSD1306_WIDTH] ^= (pf[i] >> (8-yl));

      if (oled.font->hfactor)
      {
        pv[i+SSD1306_WIDTH]   ^= (pf[i+oled.font->xsize] << yl);
        pv[i+SSD1306_WIDTH*2] ^= (pf[i+oled.font->xsize] >> (8-yl));
      }
    }

  }
/*
  else
  {
    pv = &oled_buf[oled.cursor_x + (oled.cursor_y << 4)];
    memcpy(pv, pf, oled.font->xsize);

    if (oled.font->hfactor)
    {
      pv = &oled_buf[oled.cursor_x + (oled.cursor_y << 4)+SSD1306_WIDTH];
      memcpy(pv, &pf[oled.font->xsize], oled.font->xsize);
    }
  }
  */

  oled.cursor_x += oled.font->xsize + oled.font->space;
}


void oled_put_str(char* str)
{
  while (*str) oled_put_char(*str++);
}

void oled_put_str_inv(char* str)
{
  while (*str) oled_put_char_inv(*str++);
}


void oled_put_str_xy(char* str, int16_t x, int16_t y)
{
  oled.cursor_x = x;
  oled.cursor_y = y;

  while (*str) oled_put_char(*str++);
}

void oled_put_str_xy_inv(char* str, int16_t x, int16_t y)
{
  oled.cursor_x = x;
  oled.cursor_y = y;

  while (*str) oled_put_char_inv(*str++);
}



/* Position the cursor */
void oled_set_cursor(int16_t x, int16_t y)
{
  oled.cursor_x = x;
  oled.cursor_y = y;
}

