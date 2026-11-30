/*
 * rf_rx.c  -  433 MHz receiver driver and frame parser (UART RXD / PD0)
 *
 * Frame:  [SYNC 0x7E] [LEN] [PAYLOAD x LEN] [CHECKSUM]
 * The preamble bytes (0xAA) are ignored while idle. 0x7E can never occur
 * inside a valid frame, so it always restarts the parser.
 */
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "config.h"
#include "rf_rx.h"

enum { ST_IDLE, ST_LEN, ST_DATA, ST_CSUM };

static uint8_t  state = ST_IDLE;
static uint8_t  idx;
static uint8_t  len;
static uint16_t sum;
static char     rxbuf[MAX_MSG_LEN];

static char              msg[MAX_MSG_LEN];
static volatile uint8_t  msg_len;            /* 0 = nothing waiting */

ISR(USART_RXC_vect)
{
    uint8_t status = UCSRA;
    uint8_t b      = UDR;

    if (status & ((1 << FE) | (1 << DOR) | (1 << PE))) {
        state = ST_IDLE;                      /* framing/overrun error */
        return;
    }

    if (b == PACKET_SYNC) {
        state = ST_LEN;
        return;
    }

    switch (state) {
    case ST_LEN:
        if (b == 0 || b > MAX_MSG_LEN) {
            state = ST_IDLE;
        } else {
            len   = b;
            sum   = b;
            idx   = 0;
            state = ST_DATA;
        }
        break;

    case ST_DATA:
        if (b < MSG_CHAR_MIN || b > MSG_CHAR_MAX) {
            state = ST_IDLE;
            break;
        }
        rxbuf[idx++] = (char)b;
        sum += b;
        if (idx == len) {
            state = ST_CSUM;
        }
        break;

    case ST_CSUM:
        if (b == (uint8_t)(sum % PACKET_CSUM_MOD)) {
            for (uint8_t i = 0; i < len; i++) {
                msg[i] = rxbuf[i];
            }
            msg_len = len;                    /* publish */
        }
        state = ST_IDLE;
        break;

    default:
        state = ST_IDLE;
        break;
    }
}

void rf_rx_init(void)
{
    UBRRH = (uint8_t)(UART_UBRR >> 8);
    UBRRL = (uint8_t)UART_UBRR;
    UCSRA = 0;
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);   /* 8N1 */
    UCSRB = (1 << RXEN) | (1 << RXCIE);
}

uint8_t rf_rx_take(char *dst)
{
    uint8_t n = 0;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        n = msg_len;
        for (uint8_t i = 0; i < n; i++) {
            dst[i] = msg[i];
        }
        msg_len = 0;
    }
    dst[n] = '\0';
    return n;
}
