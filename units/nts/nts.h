//-----------------------------------------------------------------------------
#ifndef _HK_NTS_H
#define _HK_NTS_H

#ifdef __cplusplus
 extern "C" {
#endif
//-----------------------------------------------------------------------------
#include "system.h"
#include "uart.h"
#include "crc.h"
#include "nts_cfg.h"
//-----------------------------------------------------------------------------
//----------------------------------------------------------------
//----------------------------------------------------------------
#define NTS_CRC_NON 0  // no crc gen/test
#define NTS_CRC_8   1  // dallas microlan
#define NTS_CRC_16  2  // modbus

#define NTS_ACK_NON 0
#define NTS_ACK     1
#define NTS_ACK_SEPARATE 2
#define NTS_ERR_UNKNOWN_CMD 1
#define NTS_ERR_LEN         2
#define NTS_ERR_PARAM       3
//----------------------------------------------------------------
//----------------------------------------------------------------
typedef struct {
    uart_t* uart;
    fpptr rx_handler;
    fpptr tx_handler;

    uint8_t  addr;
    uint8_t  crc_cfg;
    uint8_t  ack_cfg;

    uint16_t tx_size;
    uint8_t* tx_buf;

    uint16_t rx_size;
    uint8_t* rx_buf;

    uint8_t rx_ev;
    uint8_t tx_ev;
    uint8_t tx_ack_ev;
    uint8_t err_code;

    fptr cmd_list[NTS_CMD_NUM];
} nts_t;

void nts_add_cmd(nts_t* nts, uint8_t cm_index, fptr cm_handler);
void nts_send_pack(nts_t* nts);
void nts_set_error(nts_t* nts, uint8_t code);
void nts_init(nts_t* nts);

//-----------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif // __cplusplus

#endif //_HK_NTS_H
//-----------------------------------------------------------------------------
