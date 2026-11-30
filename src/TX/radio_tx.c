/*
 * radio_tx.c  -  433 MHz transmitter driver
 *
 * The FS1000A DATA pin is wired to the UART TXD pin (PD1). The UART
 * transmitter (TXEN) is only enabled while a frame is being sent; outside
 * of that, PD1 is a plain output driven LOW so the RF module is silent.
 *
 * UART settings: 2400 baud, 8 data bits, no parity, 1 stop bit.
 */
#include <avr/io.h>

#include "config.h"
#include "packet.h"
#include "radio_tx.h"

static uint8_t frame[PACKET_MAX_SIZE];

void radio_tx_init(void)
{
    RADIO_TX_DDR  |=  (1 << RADIO_TX_PIN);
    RADIO_TX_PORT &= ~(1 << RADIO_TX_PIN);   /* idle LOW = no carrier */

    UBRRH = (uint8_t)(UART_UBRR >> 8);
    UBRRL = (uint8_t)UART_UBRR;
    UCSRA = 0;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);   /* 8N1 */
}

static void uart_put(uint8_t b)
{
    while (!(UCSRA & (1 << UDRE))) {
        ;
    }
    UDR = b;
}

void radio_tx_send(const char *msg, uint8_t len)
{
    uint8_t n = packet_build(frame, msg, len);

    UCSRA = (1 << TXC);            /* clear stale TX-complete flag */
    UCSRB |= (1 << TXEN);          /* UART takes over PD1 */

    for (uint8_t i = 0; i < n; i++) {
        uart_put(frame[i]);
    }

    while (!(UCSRA & (1 << TXC))) {
        ;                          /* wait for the last byte to leave */
    }
    UCSRB &= ~(1 << TXEN);         /* PD1 back to LOW -> carrier off */
}
