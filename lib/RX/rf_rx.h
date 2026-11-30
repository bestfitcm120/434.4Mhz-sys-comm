/*
 * rf_rx.h  -  433 MHz receiver driver (RXD / PD0) and frame parser
 *
 * A receive interrupt feeds every byte into a small state machine that
 * looks for:  [SYNC 0x7E] [LEN] [PAYLOAD x LEN] [CHECKSUM]
 * Random noise and frames with a bad checksum are discarded.
 */
#ifndef RX_RF_RX_H
#define RX_RF_RX_H

#include <stdint.h>

/* Configure the UART receiver and enable its interrupt. */
void rf_rx_init(void);

/* If a valid message has arrived, copy it to 'dst' (needs
 * MAX_MSG_LEN + 1 bytes), zero-terminate it and return its length.
 * Returns 0 when nothing new has arrived. */
uint8_t rf_rx_take(char *dst);

#endif /* RX_RF_RX_H */
