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
  if (port == GPIOA) RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

#ifdef RCC_AHBENR_GPIOBEN
  if (port == GPIOB) RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
#endif

#ifdef RCC_AHBENR_GPIOCEN
  if (port == GPIOC) RCC->AHBENR |= RCC_AHBENR_GPIOCEN;
#endif

#ifdef RCC_AHBENR_GPIODEN
  if (port == GPIOD) RCC->AHBENR |= RCC_AHBENR_GPIODEN;
#endif

#ifdef RCC_AHBENR_GPIOEEN
  if (port == GPIOE) RCC->AHBENR |= RCC_AHBENR_GPIOEEN;
#endif

#ifdef RCC_AHBENR_GPIOFEN
  if (port == GPIOF) RCC->AHBENR |= RCC_AHBENR_GPIOFEN;
#endif
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
