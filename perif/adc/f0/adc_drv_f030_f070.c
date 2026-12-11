//---------------------------------------------------------------------------
#include "system.h"
#include "dma.h"
#include "adc.h"
#include "pins.h"
//---------------------------------------------------------------------------
static adc_t* adc;

void adc_int_handler(adc_t* inst)
{
  if (inst->port->ISR & ADC_ISR_EOC)
  {
    if (inst->port->ISR & ADC_ISR_OVR)
    {
      inst->port->ISR = ADC_ISR_OVR;
      inst->port->DR;
    } else
    {
      inst->buf[inst->chan_cnt++] = inst->port->DR;

      if (inst->chan_cnt == inst->chan_num) inst->chan_cnt = 0;
    }
  }

  if (inst->port->ISR & ADC_ISR_EOS)
  {
    inst->port->ISR = ADC_ISR_EOS;

    inst->chan_cnt = 0;

    if (inst->handler) inst->handler();

    inst->ready = 1;
  }
}

void ADC1_IRQHandler(void)
{
//    pin_set(GPIOA,1);

  adc_int_handler(adc);

//    pin_clr(GPIOA,1);

}

void adc_dma_handler(void)
{
  if (adc->handler) adc->handler();

  adc->ready = 1;
}

void adc_start(adc_t* inst)
{
  inst->chan_cnt = 0;

  inst->ready = 0;

  inst->port->CR = ADC_CR_ADSTART;
}



void adc_stop(adc_t* inst)
{
  inst->port->CR = ADC_CR_ADSTP;

  while (inst->port->CR & ADC_CR_ADSTART) {};
}

uint8_t adc_init(adc_t* inst)
{
//  uint8_t continuity;
//  uint8_t drive_method;
  uint8_t i;
  uint32_t ch_sel;

  if ( (inst->buf == 0) || (inst->channels == 0) || (inst->chan_num == 0) || (inst->chan_num > ADC_MAX_CHN) ) return SYS_ERR_PERIF_PAR;

  if (inst->clk_mode > 2) return SYS_ERR_PERIF_PAR;

  adc = inst;

  inst->chan_cnt = 0;

//  continuity = inst->cfg & 1;

//  drive_method =  (inst->cfg >> 1) & 1;

  RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

  inst->port->CFGR2 = inst->clk_mode<<ADC_CFGR2_CKMODE_Pos;

  ADC->CCR |= ADC_CCR_VREFEN;

  // Calibration
  inst->port->CR = ADC_CR_ADCAL ;
  while ( (inst->port->CR & ADC_CR_ADCAL) != 0)    {}

  tick_delay_us(100);

  // Enable ADC
  inst->port->CR = ADC_CR_ADEN;
  while ( (inst->port->ISR & ADC_ISR_ADRDY ) == 0) {}

  // Set sample times
  inst->port->SMPR = inst->sample_const;

  ch_sel = 0;
  for (i = 0; i <  inst->chan_num; i++) ch_sel |= 1<<inst->channels[i];

  inst->port->CHSELR = ch_sel;

  inst->port->CFGR1 = ADC_CFGR1_CONT*inst->mode;

  if (inst->drive == 0) //INT
  {
    inst->port->IER = ADC_IER_EOCIE;

    NVIC_EnableIRQ(ADC1_IRQn);
  }

  if (inst->drive == 1) //DMA
  {
    inst->dma = dma_get(DMA_ID_ADC, adc_dma_handler);

    inst->dma->CPAR  = (uint32_t) &(inst->port->DR);
    inst->dma->CMAR  = (uint32_t) inst->buf;
    inst->dma->CNDTR = inst->chan_num;
    inst->dma->CCR = DMA_CCR_MINC | DMA_CCR_MSIZE_0 | DMA_CCR_PSIZE_1 | DMA_CCR_CIRC | DMA_CCR_TCIE | DMA_CCR_EN;

    inst->port->CFGR1 |= ADC_CFGR1_DMAEN | ADC_CFGR1_DMACFG;
  }

  return 0;
}

int16_t adc_calc_vcc(int16_t vref_code)
{
  int32_t temp;

  temp = ADC_VREF_CONST * ADC_VREF_VCC / vref_code;

  return temp;
}

void adc_en(adc_t* inst)
{
  inst->port->ISR = ADC_ISR_ADRDY;

  if (inst->port->CR & ADC_CR_ADEN) return;

  // Enable ADC
  inst->port->CR = ADC_CR_ADEN;
  while ( (inst->port->ISR & ADC_ISR_ADRDY ) == 0) {};
}

void adc_dis(adc_t* inst)
{
  adc_stop(inst);

  inst->port->CR = ADC_CR_ADDIS;

  while ((inst->port->CR & ADC_CR_ADEN) != 0) {};
}

