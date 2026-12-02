/*
 * rf_rx.h  -  433 MHz Manchester ASK/OOK receiver driver (PD0) and parser
 *
 * Timer1 samples PD0 at 16 * RF_BITRATE (16 kHz) with a 3-sample glitch
 * filter, recovers Manchester bits, locks onto the 16-bit sync word 0x2DD4,
 * validates CRC-16/CCITT, and deduplicates repeated frames by sequence byte.
 */
#ifndef RX_RF_RX_H
#define RX_RF_RX_H

#include <stdint.h>

/* Configure PD0 as input (no pull-up) and start Timer1 16x sampling. */
void rf_rx_init(void);

/* If a valid message has arrived, copy it to 'dst' (needs
 * MAX_MSG_LEN + 1 bytes), zero-terminate it and return its length.
 * Returns 0 when nothing new has arrived. */
uint8_t rf_rx_take(char *dst);

#endif /* RX_RF_RX_H */
