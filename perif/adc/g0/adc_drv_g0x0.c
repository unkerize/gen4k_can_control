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
  uint8_t i;
  uint32_t chan_list;

  if ( (inst->buf == 0) || (inst->channels == 0) || (inst->chan_num == 0) || (inst->chan_num > ADC_MAX_CHN) ) return SYS_ERR_PERIF_PAR;

  if (inst->clk_mode > 2) return SYS_ERR_PERIF_PAR;

  adc = inst;

  inst->chan_cnt = 0;

//  continuity = inst->cfg & 1;

//  drive_method =  (inst->cfg >> 1) & 1;

  RCC->APBENR2 |= RCC_APBENR2_ADCEN;

  inst->port->CFGR2 = inst->clk_mode<<ADC_CFGR2_CKMODE_Pos;

  ADC->CCR = ADC_CCR_VREFEN  | (inst->clk_div<<ADC_CCR_PRESC_Pos);

  inst->port->CR |= ADC_CR_ADVREGEN;
  tick_delay_us(20); // T_ADCVREG_SETUP = 20us

  // Calibration
  inst->port->CR = ADC_CR_ADCAL ;
  while ( (inst->port->CR & ADC_CR_ADCAL) != 0)    {}

  // Enable ADC
  inst->port->CR = ADC_CR_ADEN;
  while ( (inst->port->ISR & ADC_ISR_ADRDY ) == 0) {}
  inst->port->ISR = ADC_ISR_ADRDY;
    

  // Set sample times
  inst->port->SMPR = inst->sample_const;
    
  chan_list = 0;  
  for (i = 0; i <  inst->chan_num; i++) chan_list |= 1<<inst->channels[i];

  inst->port->CHSELR = chan_list;
  while ( (inst->port->ISR & ADC_ISR_CCRDY ) == 0) {}
  inst->port->ISR = ADC_ISR_CCRDY;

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
    inst->dma->CCR = DMA_CCR_MINC | DMA_CCR_MSIZE_0 | DMA_CCR_PSIZE_1 | DMA_CCR_CIRC | DMA_CCR_TCIE | DMA_CCR_EN; //*inst->mode

    inst->port->CFGR1 |= ADC_CFGR1_DMAEN | ADC_CFGR1_DMACFG;//*inst->mode;
  }

  return 0;
}

uint8_t adc_presc(uint16_t  presc)
{
  switch (presc) {
  case 1: return 0;
  case 2: return 1;
  case 4: return 2;
  case 6: return 3;
  case 8: return 4;
  case 10: return 5;
  case 12: return 6;
  case 16: return 7;
  case 32: return 8;
  case 64: return 9;
  case 128: return 10;
  case 256: return 11;
  default: return 0;
  }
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

