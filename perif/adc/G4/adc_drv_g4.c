//---------------------------------------------------------------------------
#include "system.h"
#include "dma.h"
#include "adc.h"
#include "pins.h"
//---------------------------------------------------------------------------
static adc_t* adc_list[ADC_DEV_NUM];
//---------------------------------------------------------------------------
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
    }

    if (inst->port->ISR & ADC_ISR_EOS)
    {
      inst->port->ISR = ADC_ISR_EOS;

      inst->chan_cnt = 0;

      if (inst->handler) inst->handler();

      inst->ready = 1;
    }
  }
}
//---------------------------------------------------------------------------
void ADC1_2_IRQHandler(void)
{
//  pin_set(GPIOA,15);

  if (adc_list[0]) adc_int_handler(adc_list[0]);
  if (adc_list[1]) adc_int_handler(adc_list[1]);
//  pin_clr(GPIOA,15);
}

#if defined(ADC3)
void ADC3_IRQHandler(void)
{
  adc_int_handler(adc_list[2]);
}
#endif

#if defined(ADC4)
void ADC4_IRQHandler(void)
{
  adc_int_handler(adc_list[3]);
}
#endif

#if defined(ADC5)
void ADC4_IRQHandler(void)
{
  adc_int_handler(adc_list[4]);
}
#endif
//---------------------------------------------------------------------------
void adc_dma_handler1(void)
{
  if (adc_list[0]->handler) adc_list[0]->handler();

  adc_list[0]->ready = 1;
}

void adc_dma_handler2(void)
{
  if (adc_list[1]->handler) adc_list[1]->handler();

  adc_list[1]->ready = 1;
}

#if defined(ADC3)
void adc_dma_handler3(void)
{
  if (adc_list[2]->handler) adc_list[2]->handler();

  adc_list[2]->ready = 1;
}
#endif

#if defined(ADC4)
void adc_dma_handler4(void)
{
  if (adc_list[3]->handler) adc_list[3]->handler();

  adc_list[3]->ready = 1;
}
#endif

#if defined(ADC5)
void adc_dma_handler5(void)
{
  if (adc_list[4]->handler) adc_list[4]->handler();

  adc_list[4]->ready = 1;
}
#endif
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void adc_start(adc_t* inst)
{
  inst->chan_cnt = 0;

  inst->ready = 0;

  inst->port->CR |= ADC_CR_ADSTART;
}

void adc_stop(adc_t* inst)
{
  inst->port->CR |= ADC_CR_ADSTP;

  while (inst->port->CR & ADC_CR_ADSTART) {};
}

uint8_t adc_init(adc_t* inst)
{
  uint8_t i;

  inst->chan_cnt = 0;
  inst->ready = 0;

  if ( (inst->buf == 0) || (inst->channels == 0) ) return SYS_ERR_PERIF_PAR;

  if ( (inst->chan_num == 0) || (inst->chan_num > 16) )  return SYS_ERR_PERIF_PAR;

  if (inst->sample_const > 7)  return SYS_ERR_PERIF_PAR;

  if ( (inst->drive > 1) || (inst->mode > 1) ) return SYS_ERR_PERIF_PAR;

  if ( (inst->clk_mode > ADC_CLK_HCLK_4) || (inst->clk_div > ADC_PRESC_256) ) return SYS_ERR_PERIF_PAR;

  if ( (inst->port == ADC1) || (inst->port == ADC2) )
  {
    if (ADC12_COMMON->CCR == 0)
    {
      RCC->AHB2ENR |= RCC_AHB2ENR_ADC12EN;

      ADC12_COMMON->CCR = ADC_CCR_VREFEN | (inst->clk_mode<<ADC_CCR_CKMODE_Pos) | (inst->clk_div<<ADC_CCR_PRESC_Pos);
    }
  }

#if defined(ADC3) && !defined(ADC4)
  if (inst->port == ADC3)
  {
    if (ADC345_COMMON->CCR == 0)
    {
      RCC->AHB2ENR |= RCC_AHB2ENR_ADC345EN;

      ADC345_COMMON->CCR = ADC_CCR_VREFEN | (inst->clk_mode<<ADC_CCR_CKMODE_Pos) | (inst->clk_div<<ADC_CCR_PRESC_Pos);
    }
  }
#endif

#if defined(ADC4)
  if (inst->port == ADC3) || (inst->port == ADC4) || (inst->port == ADC5)
  {
    if (ADC345_COMMON->CCR == 0)
    {
      RCC->AHB2ENR |= RCC_AHB2ENR_ADC345EN;

      ADC345_COMMON->CCR = ADC_CCR_VREFEN | (cfg->clk_mode<<ADC_CCR_CKMODE_Pos) | (cfg->clk_div<<ADC_CCR_PRESC_Pos);
    }
  }
#endif



  inst->port->CR = 0; // ADC_CR_DEEPPWD = 0
  tick_delay_us(40);  //

  inst->port->CR |= ADC_CR_ADVREGEN;
  tick_delay_us(240); // T_ADCVREG_SETUP = 20us

  // Calibration
  inst->port->CR |= ADC_CR_ADCAL;// | ADC_CR_ADVREGEN ;
  while ( (inst->port->CR & ADC_CR_ADCAL) != 0)    {}
  tick_delay_us(40); // for PSC work, without it stall

  // Enable ADC
  inst->port->CR |= ADC_CR_ADEN;// | ADC_CR_ADVREGEN;
  while ( (inst->port->ISR & ADC_ISR_ADRDY ) == 0) {}

  // Set sample times
  inst->port->SMPR1 = 0;
  inst->port->SMPR2 = 0;

  for (i = 0; i <  ADC_MAX_CHN; i++)
  {
    if (i < 10) inst->port->SMPR1 |= inst->sample_const<<(i*3);
    else inst->port->SMPR2 |= inst->sample_const<<((i-10)*3);
  }

  inst->port->SQR1 = 0;
  inst->port->SQR2 = 0;
  inst->port->SQR3 = 0;
  inst->port->SQR4 = 0;

  for (i = 0; i <  inst->chan_num; i++)
  {
    if (i < 4) inst->port->SQR1 |= inst->channels[i] << (i*6+6);
    if ((i >= 4)  && (i < 9))  inst->port->SQR2 |= inst->channels[i] << ((i-4)*6);
    if ((i >= 9)  && (i < 14)) inst->port->SQR3 |= inst->channels[i] << ((i-9)*6);
    if ((i >= 14) && (i < 16)) inst->port->SQR4 |= inst->channels[i] << ((i-14)*6);
  }

  inst->port->SQR1 |= inst->chan_num-1;

  inst->port->CFGR |= ADC_CFGR_CONT*inst->mode | ADC_CFGR_EXTEN_0*inst->trig_en | ADC_CFGR_EXTSEL_0*inst->trig_sel;

  if (inst->drive == 0) //INT
  {
    inst->port->IER = ADC_IER_EOCIE;

    if (inst->port == ADC1)
    {
      NVIC_EnableIRQ(ADC1_2_IRQn);
      adc_list[0] = inst;
    }

    if (inst->port == ADC2)
    {
      NVIC_EnableIRQ(ADC1_2_IRQn);
      adc_list[1] = inst;
    }


#if defined(ADC3)
    if ( inst->port == ADC3)
    {
      NVIC_EnableIRQ(ADC3_IRQn);
      adc_list[2] = inst;
    }
#endif

#if defined(ADC4)
    if ( inst->port == ADC4)
    {
      NVIC_EnableIRQ(ADC4_IRQn);
      adc_list[3] = inst;
    }
#endif

#if defined(ADC5)
    if ( inst->port == ADC5)
    {
      NVIC_EnableIRQ(ADC5_IRQn);
      adc_list[4] = inst;
    }
#endif
  }

  if (inst->drive == 1) //DMA
  {
    if (inst->port == ADC1)
    {
      inst->dma = dma_get(DMA_ID_ADC1, adc_dma_handler1);
      adc_list[0] = inst;
    }

    if (inst->port == ADC2)
    {
      inst->dma = dma_get(DMA_ID_ADC2, adc_dma_handler2);
      adc_list[1] = inst;
    }

#if defined(ADC3)
    if (inst->port == ADC3)
    {
      inst->dma = dma_get(DMA_ID_ADC3, adc_dma_handler3);
      adc_list[2] = inst;
    }
#endif

#if defined(ADC4)
    if (inst->port == ADC4)
    {
      inst->dma = dma_get(DMA_ID_ADC4, adc_dma_handler4);
      adc_list[3] = inst;
    }
#endif

#if defined(ADC5)
    if (inst->port == ADC5)
    {
      inst->dma = dma_get(DMA_ID_ADC5, adc_dma_handler5);
      adc_list[4] = inst;
    }
#endif

    inst->port->CFGR |= ADC_CFGR_DMAEN | ADC_CFGR_DMACFG;

    inst->dma->CPAR  = (uint32_t) &(inst->port->DR);
    inst->dma->CMAR  = (uint32_t) inst->buf;
    inst->dma->CNDTR = inst->chan_num;
    inst->dma->CCR = DMA_CCR_MINC | DMA_CCR_MSIZE_0*1 | DMA_CCR_PSIZE_0*2 | DMA_CCR_CIRC | DMA_CCR_TCIE | DMA_CCR_EN;
  }

  return 0;
}

int16_t adc_calc_vcc(int16_t vref_sample)
{
  int32_t temp;

  temp = ADC_VREF_CONST * ADC_VREF_VCC / vref_sample;

  return temp;
}

void adc_set_clk_rcc(uint8_t adc12, uint8_t adc345)
{
//#define ADC_CLK_RCC_SYSCLK 2
//#define ADC_CLK_RCC_PLL_P  1

  RCC->CCIPR &= ~RCC_CCIPR_ADC12SEL_Msk;
  RCC->CCIPR |= RCC_CCIPR_ADC12SEL_0*adc12;

#ifdef RCC_CCIPR_ADC345SEL_0
  RCC->CCIPR &= ~RCC_CCIPR_ADC345SEL_Msk;
  RCC->CCIPR |= RCC_CCIPR_ADC345SEL_0*adc345;
#endif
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
