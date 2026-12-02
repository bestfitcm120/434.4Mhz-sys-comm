/*
 * radio_tx.h  -  433 MHz transmitter driver (FS1000A/XY-FS on PD1)
 *
 * Uses Timer1 CTC to bit-bang a 1000 bps Manchester-encoded frame on PD1.
 * Outside transmissions PD1 is held LOW so the module emits no carrier.
 */
#ifndef TX_RADIO_TX_H
#define TX_RADIO_TX_H

#include <stdint.h>

/* Configure Timer1 for 2*RF_BITRATE interrupts and park PD1 low. */
void radio_tx_init(void);

/* Send one message as a Manchester-encoded RF packet (repeated RF_TX_REPEATS
 * times). Blocks until all repeats have finished transmitting. */
void radio_tx_send(const char *msg, uint8_t len);

#endif /* TX_RADIO_TX_H */
