//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void gpio_cfg(GPIO_TypeDef* port,uint8_t pin, uint32_t pin_cfg)
{
  uint8_t dir;
  uint8_t outtype;
  uint8_t intype;
  uint8_t outspeed;
  uint16_t alter;
  uint8_t alter_num;

  dir      = (pin_cfg >> _PIO_DIR_POS) & 0x03;
  outtype  = (pin_cfg >> _PIO_OUT_TYPE_POS) & 0x01;
  intype   = (pin_cfg >> _PIO_IN_TYPE_POS) & 0x03;
  outspeed = (pin_cfg >> _PIO_OUT_SPEED_POS) & 0x03;
  alter    = (pin_cfg >> _PIO_ALTERF_POS) & 0x01;
  alter_num = (pin_cfg >> PIO_ALTERF_NUM_POS) & 0xff;

  if(dir == _PIO_ANALOG)
  {
      port->MODER |= 0x3 << (pin*2);
      return;
  }

  port->MODER &= ~(0x3 << (pin*2));

  port->PUPDR &=  ~(0x3 << (pin*2));
  if (intype == _PIO_IN_TYPE_PULLUP) port->PUPDR |=  0x1 << (pin*2);
  if (intype == _PIO_IN_TYPE_PULLDN) port->PUPDR |=  0x2 << (pin*2);

  if (outtype == _PIO_OUT_TYPE_PUSHPULL )
    port->OTYPER &= ~(1<<pin);
  else
    port->OTYPER |= 1<<pin; //   _PIO_OUT_TYPE_OPENDRAIN

  port->OSPEEDR &= ~(0x3 << (pin*2));
  switch (outspeed)
  {
      case _PIO_OUT_SPEED_LOW:
          port->OSPEEDR |= 0x0 << (pin*2);
          break;
      case _PIO_OUT_SPEED_MED:
           port->OSPEEDR |= 0x1 << (pin*2);
          break;
      case _PIO_OUT_SPEED_HIGH :
          port->OSPEEDR |= 0x3 << (pin*2);
          break;
      default:
          port->OSPEEDR |= 0x3 << (pin*2);
          break;
  }

  if (alter == _PIO_ALTERF_ALTER)
  {
      port->MODER |= 0x2 << (pin*2);

      port->AFR[pin/8] &= ~(0xf<<((pin%8) *4));
      port->AFR[pin/8] |= alter_num<<((pin%8)*4);
      return;
  }


  if(dir == _PIO_INPUT) return;

  if(dir == _PIO_OUTPUT) {port->MODER |= 0x1 << (pin*2);}
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void gpio_clk_en(GPIO_TypeDef* port)
{
  if (port == GPIOA) RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

#if defined(RCC_APB2ENR_IOPBEN)
  if (port == GPIOB) RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
#endif

#if defined(RCC_APB2ENR_IOPCEN)
  if (port == GPIOC) RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
#endif

#if defined(RCC_APB2ENR_IOPDEN)
  if (port == GPIOD) RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
#endif

#if defined(RCC_APB2ENR_IOPEEN)
  if (port == GPIOE) RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;
#endif

#if defined(RCC_APB2ENR_IOPFEN)
  if (port == GPIOF) RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
#endif

#if defined(RCC_APB2ENR_IOPGEN)
  if (port == GPIOG) RCC->APB2ENR |= RCC_APB2ENR_IOPGEN;
#endif
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------








//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void gpioCFG(GPIO_TypeDef* port,uint8_t pin, uint32_t pincfg)
{
  volatile uint32_t* reg;
  uint8_t pos;

  uint8_t dir;
  uint8_t outtype;
  uint8_t intype;
  uint8_t outspeed;
  uint8_t alter;
//  uint8_t alter_n;

  dir      = pincfg & gpd_msk;
  outtype  = pincfg & gpot_msk;
  intype   = pincfg & gpit_msk;
  outspeed = pincfg & gpos_msk;
  alter    = pincfg & gpaf_msk;
//  alter_n  = pincfg >> gpaf_indx_bp)  & gpaf_indx_msk;

  if (pin<8) reg = &port->CRL ;else reg = &port->CRH;
  pos = (pin % 8) * 4;

  *reg &= ~(0xf << pos);

  if(dir == gpd_input)
  {
      if (intype == gpit_nopull)
      {
        *reg |=  0x00 << pos;
        *reg |=  0x01 << (pos+2);
      } else

      if (intype == gpit_pullup)
      {
        *reg |=  0x00 << pos;
        *reg |=  0x02 << (pos+2);
         port->ODR |= 1<<pin;
      } else

      if (intype == gpit_pulldn)
      {
        *reg |=  0x00 << pos;
        *reg |=  0x02 << (pos+2);
         port->ODR &= ~(1<<pin);
      }
      return;
  }

  if(dir == gpd_analog) return; // mode, cnf bits already=0

  if(dir == gpd_output)
  {
      if (outspeed == gpos_lo) *reg |= 0x02 << pos; else
      if (outspeed == gpos_me) *reg |= 0x01 << pos; else
      if (outspeed == gpos_hi) *reg |= 0x03 << pos;

      if (alter == gpaf_no)
      {
          if(outtype == gpot_pushpull)  *reg |=  0x00 << (pos+2);
          else                          *reg |=  0x01 << (pos+2); //opendrain
      } else // alter == gpaf_alter
      {
          if(outtype == gpot_pushpull) *reg |=  0x02 << (pos+2);
          else                         *reg |=  0x03 << (pos+2);  //opendrain
      }
  }
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void gpioEN_RCC(GPIO_TypeDef* port)
{
  if (port == GPIOA) RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

#if defined(RCC_APB2ENR_IOPBEN)
  if (port == GPIOB) RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
#endif

#if defined(RCC_APB2ENR_IOPCEN)
  if (port == GPIOC) RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
#endif

#if defined(RCC_APB2ENR_IOPDEN)
  if (port == GPIOD) RCC->APB2ENR |= RCC_APB2ENR_IOPDEN;
#endif

#if defined(RCC_APB2ENR_IOPEEN)
  if (port == GPIOE) RCC->APB2ENR |= RCC_APB2ENR_IOPEEN;
#endif

#if defined(RCC_APB2ENR_IOPFEN)
  if (port == GPIOF) RCC->APB2ENR |= RCC_APB2ENR_IOPFEN;
#endif

#if defined(RCC_APB2ENR_IOPGEN)
  if (port == GPIOG) RCC->APB2ENR |= RCC_APB2ENR_IOPGEN;
#endif
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
