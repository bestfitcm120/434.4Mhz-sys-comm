/*
 * radio_tx.h  -  433 MHz transmitter driver (FS1000A on UART TXD / PD1)
 *
 * The UART transmitter is only enabled while a frame is being sent. The
 * rest of the time PD1 is held LOW so the module stays silent instead of
 * transmitting a constant carrier.
 */
#ifndef TX_RADIO_TX_H
#define TX_RADIO_TX_H

#include <stdint.h>

/* Configure UART baud rate / frame format and park PD1 low. */
void radio_tx_init(void);

/* Send one message as a framed packet. Blocks until the last byte has
 * left the UART (about 0.1 s for a 16-character message). */
void radio_tx_send(const char *msg, uint8_t len);

#endif /* TX_RADIO_TX_H */
