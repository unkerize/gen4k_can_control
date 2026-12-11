
#include "system.h"
#include "uart.h"
#include "pins.h"
#include <stdint.h>
#include "nts.h"
#include "nts_cfg.h"


void nts_add_cmd(nts_t* nts, uint8_t cm_index, fptr cm_handler)
{
  if (cm_index  > (NTS_CMD_NUM-1) ) return;

  nts->cmd_list[cm_index] = cm_handler;
}

void nts_set_error(nts_t* nts, uint8_t code)
{
  nts->err_code = code;
  nts->tx_buf[2] = code;
  nts->tx_size = 3;
}

void nts_send_pack(nts_t* nts)
{
  uint16_t crc;

  if (nts->tx_size < 2) return;

  nts->tx_buf[0] = nts->rx_buf[0];
  nts->tx_buf[1] = nts->rx_buf[1];

  if (nts->err_code)
  {
    nts->tx_buf[1] |= 0x80;
    nts->err_code = 0;
  }

  switch(nts->crc_cfg)
  {
  case NTS_CRC_NON:
    break;
  case  NTS_CRC_8:
    nts->tx_buf[nts->tx_size] = calcCRC8(nts->tx_buf, nts->tx_size);
    nts->tx_size++;
    break;
  case NTS_CRC_16:
    crc = calcCRC16(nts->tx_buf, nts->tx_size);

    nts->tx_buf[nts->tx_size+0] = crc & 0xff;
    nts->tx_buf[nts->tx_size+1] = (crc>>8) & 0xff;

    nts->tx_size += 2;
    break;
  }

  uart_send_pack(nts->uart, nts->tx_buf, nts->tx_size);
}


void nts_rx_handler(uint32_t tag)
{
  nts_t* nts;

  nts = (nts_t*) tag;

  nts->rx_size = uart_rx_size(nts->uart);

  uart_rx_reset(nts->uart);

  if (nts->rx_size == 0) return;

  if (nts->rx_buf[0] != nts->addr) return;

  switch(nts->crc_cfg)
  {
  case NTS_CRC_NON:
    if (nts->rx_size < 2) return;
    break;

  case NTS_CRC_8:
    if (nts->rx_size < 3) return;
    if (calcCRC8(nts->rx_buf, nts->rx_size--) ) return;
    if (testForZero(nts->rx_buf, nts->rx_size) ) return;
    break;

  case NTS_CRC_16:
    if (nts->rx_size < 4) return;
    if (calcCRC16(nts->rx_buf, nts->rx_size) ) return;
    nts->rx_size -= 2 ;
    break;
  };

  nts->tx_size = 0;
  nts->err_code = 0;

  if (nts->rx_handler) nts->rx_handler(tag);

  if ( (nts->rx_buf[1] >= NTS_CMD_NUM) || (nts->cmd_list[nts->rx_buf[1]] == 0) )
    nts_set_error(nts, NTS_ERR_UNKNOWN_CMD);
  else
    nts->cmd_list[nts->rx_buf[1]]();

  if (nts->ack_cfg > 0)
  {
    if (nts->ack_cfg == NTS_ACK_SEPARATE) st_set_event(nts->tx_ack_ev, tag);
    else nts_send_pack(nts);
  }
}

void nts_tx_ack_handler(uint32_t tag)
{
  nts_t* nts;

  nts = (nts_t*) tag;

  nts_send_pack(nts);
}


void nts_uart_rx_handler(uint32_t tag)
{
  nts_t* nts;

  nts = (nts_t*) tag;

  st_set_event(nts->rx_ev, tag);
}

void nts_uart_tx_handler(uint32_t tag)
{
  nts_t* nts;

  nts = (nts_t*) tag;

  st_set_event(nts->tx_ev, tag);
}

void nts_tx_handler(uint32_t tag)
{
  nts_t* nts;

  nts = (nts_t*) tag;

  if (nts->tx_handler) nts->tx_handler(tag);
}


void nts_init(nts_t* nts)
{
  nts->uart->tag = (uint32_t) nts;

  nts->rx_ev = st_add_task(nts_rx_handler, SYS_STF_EVENT);
  nts->uart->rx_handler = nts_uart_rx_handler;

  if (nts->ack_cfg == NTS_ACK_SEPARATE) nts->tx_ack_ev = st_add_task(nts_tx_ack_handler, SYS_STF_EVENT);

  if (nts->tx_handler)
  {
    nts->tx_ev = st_add_task(nts_tx_handler, SYS_STF_EVENT);
    nts->uart->tx_handler = nts_uart_tx_handler;
  }
}
