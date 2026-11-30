/*
 * serial_rx.h  -  line receiver for the PC / USB-TTL terminal (UART RXD / PD0)
 *
 * Characters typed in the terminal are collected by an interrupt. When
 * Enter (CR or LF) is received, the line becomes available to the main
 * loop. Only printable ASCII is stored.
 */
#ifndef TX_SERIAL_RX_H
#define TX_SERIAL_RX_H

#include <stdint.h>

/* Enable the UART receiver and its interrupt. */
void serial_rx_init(void);

/* If a complete line is waiting, copy it to 'dst' (needs MAX_MSG_LEN
 * bytes, no terminator added) and return its length.
 * Returns 0 if nothing is waiting. */
uint8_t serial_rx_take(char *dst);

#endif /* TX_SERIAL_RX_H */
