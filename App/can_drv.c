//---------------------------------------------------------------------------
#include "system.h"
#include <string.h>
#include "can_drv.h"
//---------------------------------------------------------------------------
#define CAN_NBTP_125K 0x06470A03
#define CAN_NBTP_VALUE CAN_NBTP_125K

#define CAN_SYNC_QUANTA_PRE 40 // 160/40 = 1/4 usec
#define CAN_SYNC_SEG1 8 //
#define CAN_SYNC_SEG2 8 //


fpptr can_rx_int_handler; // uint32_t fifo_indx : 0/1
fpptr can_tx_int_handler; // uint32_t tx_state  : 0-fail, 1-ok

uint32_t can_addr_flt_std;
uint32_t can_addr_flt_ext;
uint32_t can_addr_rx_fifo0;
uint32_t can_addr_rx_fifo1;
uint32_t can_addr_tx_ev_fifo;
uint32_t can_addr_tx_fifo;

uint8_t can_tx_state;     // 0:TX_FAIL 1:TX_OCCURED_OK
uint8_t can_tx_fifo_indx;

uint8_t can_rx0_state;  // RX_FIFO_0 / ID_11b
uint8_t can_rx1_state;  // RX_FIFO_1 / ID_29b


void can_calc_addr(void)
{
  uint32_t ram_cnt;

  can_addr_flt_std =    (SRAMCAN_BASE + SRAMCAN_FLSSA);
  can_addr_flt_ext =    (SRAMCAN_BASE + SRAMCAN_FLESA);
  can_addr_rx_fifo0 =   (SRAMCAN_BASE + SRAMCAN_RF0SA);
  can_addr_rx_fifo1 =   (SRAMCAN_BASE + SRAMCAN_RF1SA);
  can_addr_tx_ev_fifo = (SRAMCAN_BASE + SRAMCAN_TEFSA);
  can_addr_tx_fifo =    (SRAMCAN_BASE + SRAMCAN_TFQSA);

  for (ram_cnt = SRAMCAN_BASE; ram_cnt < (SRAMCAN_BASE + SRAMCAN_SIZE); ram_cnt += 4U)
  {
    *(uint32_t *)(ram_cnt) = 0x00000000U;
  }
}


uint8_t can_add_tx_msg(can_tx_t* tx)
{
  uint8_t put_index;
  uint32_t  tx_w1;
  uint32_t  tx_w2;
  uint32_t* tx_addr;
  uint8_t byte_cnt;

  if ((FDCAN1->TXFQS & FDCAN_TXFQS_TFQF) != 0) return CAN_ERR_TX_FIFO_FULL;

  put_index = ((FDCAN1->TXFQS & FDCAN_TXFQS_TFQPI) >> FDCAN_TXFQS_TFQPI_Pos);
  
  can_tx_fifo_indx = put_index;

  if (tx->id_type ==  CAN_ID_STD)
  {
    tx_w1 = (tx->error_state_indy << 31) | // ESI [Error_State_Indicator
            (0 << 30) |                        // id_std[11b]
            (tx->tx_frame_type<<29) |      // 0-data_frame, 1-remote_frame
            (tx->id << 18);                // id_11b
  } else
  {
    tx_w1 = (tx->error_state_indy << 31) | // ESI [Error_State_Indicator
            (1 << 30) |                        // id_ext[29b]
            (tx->tx_frame_type<<29) |      // 0-data_frame, 1-remote_frame
            (tx->id);                      // id_29b
  }

  tx_w2 = (tx->msg_marker << 24) |
          (tx->tx_ev_cntrl << 23) |      // 0-event_not_store, 1-event_store
          (tx->fd_format << 21) |        // 0-classic_can, 1-fd_can
          (tx->bit_rate_switch << 20) |  // 0-bit_rate_switch_off, 1-bit_rate_switch_on
          (tx->data_len << 16);          // data_length

  tx_addr = (uint32_t*)(can_addr_tx_fifo + put_index * SRAMCAN_TFQ_SIZE);

  *tx_addr = tx_w1;
  tx_addr++;
  *tx_addr = tx_w2;
  tx_addr++;

  for (byte_cnt = 0; byte_cnt < tx->data_len; byte_cnt += 4U)
  {
    *tx_addr =  (((uint32_t)tx->buf[byte_cnt + 3U] << 24U) |
                  ((uint32_t)tx->buf[byte_cnt + 2U] << 16U) |
                  ((uint32_t)tx->buf[byte_cnt + 1U] << 8U)  |
                  (uint32_t)tx->buf[byte_cnt + 0U]);
    tx_addr++;
  }

  FDCAN1->TXBAR = ((uint32_t)1 << put_index);
  
  can_tx_state = 0;

  return 0;
}

/*
uint8_t can_get_rxfifo_level(uint8_t indx)
{
  uint32_t level;

  if (indx == 0) level = FDCAN1->RXF0S & FDCAN_RXF0S_F0FL;
  else level = FDCAN1->RXF1S & FDCAN_RXF1S_F1FL;

  return level;
}
*/


uint8_t can_get_rxfifo(uint8_t fifo_indx, can_rx_t* rx)
{
  uint8_t get_indx;
  uint32_t* rx_addr;
  uint8_t  *p_data;

  if (fifo_indx == 0)
  {
    if ((FDCAN1->RXF0S & FDCAN_RXF0S_F0FL) == 0U) return CAN_ERR_RX_FIFO_0_EMPTY;

    get_indx  = ((FDCAN1->RXF0S & FDCAN_RXF0S_F0GI) >> FDCAN_RXF0S_F0GI_Pos);
    rx_addr = (uint32_t*)(can_addr_rx_fifo0 + (get_indx * SRAMCAN_RF0_SIZE));
  } else
  {
    if ((FDCAN1->RXF1S & FDCAN_RXF1S_F1FL) == 0U) return CAN_ERR_RX_FIFO_1_EMPTY;

    get_indx  = ((FDCAN1->RXF1S & FDCAN_RXF1S_F1GI) >> FDCAN_RXF1S_F1GI_Pos);
    rx_addr = (uint32_t*)(can_addr_rx_fifo1 + (get_indx * SRAMCAN_RF1_SIZE));
  }

  rx->id_type = (*rx_addr & FDCAN_ELEMENT_MASK_XTD) != 0;

  if (rx->id_type == 0) rx->id = ((*rx_addr & FDCAN_ELEMENT_MASK_STDID) >> 18U);
  else rx->id = (*rx_addr & FDCAN_ELEMENT_MASK_EXTID);


  rx->rx_frame_type = (*rx_addr & FDCAN_ELEMENT_MASK_RTR) != 0;

  rx->error_state_indy = (*rx_addr & FDCAN_ELEMENT_MASK_ESI) != 0;

  rx_addr++;

  rx->rx_timestamp = (*rx_addr & FDCAN_ELEMENT_MASK_TS);

  rx->data_len = (*rx_addr >> 16) & 0xf;

  rx->bit_rate_switch = (*rx_addr & FDCAN_ELEMENT_MASK_BRS) != 0;

  rx->fd_format = (*rx_addr & FDCAN_ELEMENT_MASK_FDF) != 0;

  rx->rx_filter_indx = (*rx_addr >> 24) & 0x7f;

  rx->is_filter_match = (*rx_addr & FDCAN_ELEMENT_MASK_ANMF) != 0;

  rx_addr++;

  p_data = (uint8_t *)rx_addr;

  if(rx->data_len) memcpy(rx->buf, p_data, rx->data_len);

  if (fifo_indx == 0) FDCAN1->RXF0A = get_indx;
  else FDCAN1->RXF1A = get_indx;

  return 0;
}
  
void FDCAN1_IT0_IRQHandler(void) //RX_INT
{
  if (FDCAN1->IR & FDCAN_IR_RF1N) //FIFO_1 -> ID_29b
  {
    FDCAN1->IR = FDCAN_IR_RF1N;
    
    can_rx1_state = 1;
    
    if (can_rx_int_handler) can_rx_int_handler(1);
  }
  
  if (FDCAN1->IR & FDCAN_IR_RF0N) //FIFO_1 -> ID_11b
  {
    FDCAN1->IR = FDCAN_IR_RF0N;
    
    can_rx0_state = 1;
    
    if (can_rx_int_handler) can_rx_int_handler(0);
  }
}

void FDCAN1_IT1_IRQHandler(void) //TX_INT
{
  if (FDCAN1->IR & FDCAN_IR_TFE) //TX_FIFO_EMPTY
  {
    FDCAN1->IR = FDCAN_IR_TFE;
    
    can_tx_state = (FDCAN1->TXBTO & (1<<can_tx_fifo_indx) ) != 0; // TX_OCCURED
    
    if (can_tx_int_handler) can_tx_int_handler(can_tx_state);
  }
}

uint8_t can_tx_active(void)
{
  return (FDCAN1->TXBRP & (1<<can_tx_fifo_indx) ) != 0;
}

uint8_t can_tx_status(void)
{
  return can_tx_state;
}

uint8_t can_rx0_status(void)
{
  return can_rx0_state;
}

uint8_t can_rx1_status(void)
{
  return can_rx1_state;
}


void can_rx0_reset(void)
{
  can_rx0_state = 0;
}

void can_rx1_reset(void)
{
  can_rx1_state = 0;
}


uint32_t can_get_psr(void)
{
  return FDCAN1->PSR;
}

uint32_t can_get_ecr(void)
{
  return FDCAN1->ECR;
}

uint32_t can_get_rxf1s(void)
{
  return FDCAN1->RXF1S;
}

void can_restart(void)
{
  if (FDCAN1->CCCR & FDCAN_CCCR_INIT) FDCAN1->CCCR &= ~FDCAN_CCCR_INIT;
}

void can_set_mode(uint8_t mode)
{
  uint32_t guard;

  FDCAN1->CCCR |= FDCAN_CCCR_INIT;

  guard = 100000;
  while (((FDCAN1->CCCR & FDCAN_CCCR_INIT) == 0) && guard) guard--;

  FDCAN1->CCCR |= FDCAN_CCCR_CCE;

  FDCAN1->CCCR &= ~(FDCAN_CCCR_MON | FDCAN_CCCR_TEST);
  FDCAN1->TEST &= ~FDCAN_TEST_LBCK;

  if (mode == CAN_MODE_MONITOR) FDCAN1->CCCR |= FDCAN_CCCR_MON;

  if (mode == CAN_MODE_LOOPBACK)
  {
    FDCAN1->CCCR |= FDCAN_CCCR_TEST;
    FDCAN1->TEST |= FDCAN_TEST_LBCK;
  }

  FDCAN1->CCCR &= ~FDCAN_CCCR_INIT;
}

void can_init(fpptr tx_h, fpptr rx_h)
{
  can_rx_int_handler = rx_h; // uint32_t fifo_indx : 0/1
  can_tx_int_handler = tx_h; // uint32_t tx_state  : 0-fail, 1-ok
  
  RCC->APB1ENR1 |= RCC_APB1ENR1_FDCANEN;
  RCC->CCIPR &= ~RCC_CCIPR_FDCANSEL;
  RCC->CCIPR |= RCC_CCIPR_FDCANSEL_0 * 2; //can_clk ->PCLK

  can_calc_addr();

  FDCAN1->CCCR = FDCAN_CCCR_INIT | FDCAN_CCCR_CCE;

  FDCAN1->CCCR |= FDCAN_CCCR_PXHD | FDCAN_CCCR_DAR;

  FDCAN1->RXGFC = 1 << FDCAN_RXGFC_ANFE_Pos | 0 << FDCAN_RXGFC_ANFS_Pos;

  FDCAN1->NBTP = CAN_NBTP_VALUE;
  
  FDCAN1->ILS = FDCAN_ILS_TFERR;
  FDCAN1->ILE = FDCAN_ILE_EINT0 | FDCAN_ILE_EINT1;
  
  FDCAN1->IE = FDCAN_IE_RF1NE | FDCAN_IE_RF0NE | FDCAN_IE_TFEE;
  
  NVIC_EnableIRQ(FDCAN1_IT0_IRQn);
  NVIC_EnableIRQ(FDCAN1_IT1_IRQn);
  
  FDCAN1->CCCR &= ~FDCAN_CCCR_INIT;
}

//---------------------------------------------------------------------------
