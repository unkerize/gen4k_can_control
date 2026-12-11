//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#ifndef _HK_ADC_H
#define _HK_ADC_H

#ifdef __cplusplus
 extern "C" {
#endif
//----------------------------------------------
#include "system.h"
#include "adc_drv.h"
//---------------------------------------------------------------------------

#define ADC_MODE_SINGLE  0
#define ADC_MODE_CONT    1

#define ADC_DRIVE_INT  0
#define ADC_DRIVE_DMA  1

typedef struct {
  ADC_TypeDef* port;
  DMA_Channel_TypeDef* dma;
  fptr handler;

  int16_t* buf;
  uint8_t* channels;
  uint8_t sample_const;

  uint8_t chan_num;

  uint8_t clk_mode;
  uint8_t clk_div;

  uint8_t mode;      // 0-single, 1-continues
  uint8_t drive;     // 0-int, 1-dma

  uint8_t trig_en;   // 0-not used, 1-positiv, 2-negative, 3-togle
  uint8_t trig_sel;  //

  uint8_t chan_cnt;
  uint8_t ready;
} adc_t;
//---------------------------------------------------------------------------
uint8_t adc_init(adc_t* inst);

void adc_start(adc_t* inst);
void adc_stop(adc_t* inst);
uint8_t adc_ready(adc_t* inst);

int16_t adc_calc_vcc(int16_t vref_sample);
void adc_set_clk_rcc(uint8_t adc12, uint8_t adc345);
void adc_en(adc_t* inst);
void adc_dis(adc_t* inst);


//---------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif // _HK_ADC_H





