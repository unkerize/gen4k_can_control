
uint8_t i2c_wait(i2c_t* inst, uint16_t sym)
{
  uint32_t start;
  uint32_t timeout;

  timeout = i2c_calc_timeout(inst->scl_freq, sym);

  start = tick_get_count();

  while (i2c_busy(inst) )
  {
    if ( ( tick_get_count() -  start) > timeout )
    {
      i2c_reset(inst);
      inst->error = I2C_ERROR_TIMEOUT;
      break;
    }
  };

  return inst->error;
}


#if defined(GPIO_MODER_MODE0) || defined(GPIO_MODER_MODER0)
static void i2c_pin_mode(GPIO_TypeDef* port, uint8_t pin, uint32_t mode)
{
  port->MODER = (port->MODER & ~(3UL << (pin * 2))) | (mode << (pin * 2));
}

uint8_t i2c_bus_recover(i2c_t* inst)
{
  uint32_t scl_mode;
  uint32_t sda_mode;
  uint8_t i;

  if ( (inst->scl_port == 0) || (inst->sda_port == 0) ) return 0;

  i2c_reset(inst);

  scl_mode = (inst->scl_port->MODER >> (inst->scl_pin * 2)) & 3;
  sda_mode = (inst->sda_port->MODER >> (inst->sda_pin * 2)) & 3;

  // pins are open drain: output 1 = released
  inst->scl_port->BSRR = 1UL << inst->scl_pin;
  inst->sda_port->BSRR = 1UL << inst->sda_pin;
  i2c_pin_mode(inst->scl_port, inst->scl_pin, 1);
  i2c_pin_mode(inst->sda_port, inst->sda_pin, 1);
  tick_delay_us(5);

  // clock out the slave that holds SDA low
  for (i = 0; (i < 9) && ((inst->sda_port->IDR & (1UL << inst->sda_pin)) == 0); i++)
  {
    inst->scl_port->BSRR = 1UL << (inst->scl_pin + 16);
    tick_delay_us(5);
    inst->scl_port->BSRR = 1UL << inst->scl_pin;
    tick_delay_us(5);
  }

  // STOP: SDA low -> high while SCL high
  inst->scl_port->BSRR = 1UL << (inst->scl_pin + 16);
  tick_delay_us(5);
  inst->sda_port->BSRR = 1UL << (inst->sda_pin + 16);
  tick_delay_us(5);
  inst->scl_port->BSRR = 1UL << inst->scl_pin;
  tick_delay_us(5);
  inst->sda_port->BSRR = 1UL << inst->sda_pin;
  tick_delay_us(5);

  i = ((inst->sda_port->IDR & (1UL << inst->sda_pin)) == 0);

  i2c_pin_mode(inst->scl_port, inst->scl_pin, scl_mode);
  i2c_pin_mode(inst->sda_port, inst->sda_pin, sda_mode);

  return i;
}
#else
uint8_t i2c_bus_recover(i2c_t* inst)
{
  i2c_reset(inst);
  return 0;
}
#endif


uint8_t i2c_write_byte_wait(i2c_t* inst, uint8_t value)
{
  i2c_write_block(inst, &value, 1);
  return i2c_wait(inst, 1);
}

uint8_t i2c_write_block_wait(i2c_t* inst, uint8_t* buf, uint16_t size)
{
  i2c_write_block(inst, buf, size);
  return i2c_wait(inst, size);
}


uint8_t i2c_read_byte_wait(i2c_t* inst, uint8_t* value)
{
  i2c_read_block(inst, value, 1);
  return i2c_wait(inst, 1);
}

uint8_t i2c_read_block_wait(i2c_t* inst, uint8_t* buf, uint16_t size)
{
  i2c_read_block(inst, buf, size);
  return i2c_wait(inst, size);
}


void i2c_set_addr(i2c_t* inst, uint8_t adr)
{
  inst->addr = adr;
}

uint8_t i2c_test_addr(i2c_t* inst, uint8_t adr) // return 0:ok, 1=err
{
  inst->addr = adr;

  i2c_write_block(inst, inst->buf, 0);

  return i2c_wait(inst, 1);
}


uint8_t i2c_busy(i2c_t* inst)
{
  return inst->busy;
}

uint32_t i2c_calc_timeout(uint8_t f_scl, uint16_t sym_num)
{
  uint32_t temp;
  switch (f_scl)  {
    case I2C_FSCL_10KHZ: {temp = I2C_SYM_LEN_10KHZ; break;}
    case  I2C_FSCL_100KHZ: {temp = I2C_SYM_LEN_100KHZ; break;}
    case I2C_FSCL_400KHZ: {temp = I2C_SYM_LEN_400KHZ; break;}
    case I2C_FSCL_1000KHZ: {temp = I2C_SYM_LEN_1000KHZ; break;}
  }

  return temp*sym_num + temp;
}
