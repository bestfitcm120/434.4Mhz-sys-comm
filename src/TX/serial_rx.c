/*
 * serial_rx.c  -  line receiver for the PC / USB-TTL terminal (PD0 / RXD)
 *
 * The receive interrupt builds a line character by character. On CR or LF
 * a non-empty line is published to the main loop. If the main loop has not
 * collected the previous line yet, the newest one replaces it.
 */
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "config.h"
#include "serial_rx.h"

static char     line[MAX_MSG_LEN];        /* line being typed        */
static uint8_t  line_len;

static char     done[MAX_MSG_LEN];        /* completed line          */
static uint8_t  done_len;                 /* 0 = nothing waiting     */

ISR(USART_RXC_vect)
{
    char c = (char)UDR;

    if (c == '\r' || c == '\n') {
        if (line_len > 0) {
            for (uint8_t i = 0; i < line_len; i++) {
                done[i] = line[i];
            }
            done_len = line_len;
        }
        line_len = 0;
        return;
    }

    if ((uint8_t)c < MSG_CHAR_MIN || (uint8_t)c > MSG_CHAR_MAX) {
        return;                           /* ignore non-printable / '~' */
    }
    if (line_len < MAX_MSG_LEN) {
        line[line_len++] = c;
    }
}

void serial_rx_init(void)
{
    line_len = 0;
    done_len = 0;

    UBRRH = (uint8_t)(UART_UBRR >> 8);
    UBRRL = (uint8_t)UART_UBRR;
    UCSRA = 0;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);   /* 8N1 */
    UCSRB = (1 << RXEN) | (1 << RXCIE);
}

uint8_t serial_rx_take(char *dst)
{
    uint8_t n = 0;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        n = done_len;
        for (uint8_t i = 0; i < n; i++) {
            dst[i] = done[i];
        }
        done_len = 0;
    }
    return n;
}
