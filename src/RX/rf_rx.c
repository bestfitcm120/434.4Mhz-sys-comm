/*
 * rf_rx.c  -  433 MHz Manchester ASK/OOK receiver driver and parser (PD0)
 *
 * Timer1 samples PD0 at 16 * RF_BITRATE (16 kHz, 62.5 us/tick):
 *   1T (half-bit, 500 us)  = 8 ticks  (accepted:  4..12 ticks)
 *   2T (full-bit, 1000 us) = 16 ticks (accepted: 13..22 ticks)
 *
 * Manchester convention (MSB-first, matching radio_tx.c):
 *   mid-bit falling edge (level == 0) -> bit '1'
 *   mid-bit rising edge  (level == 1) -> bit '0'
 *
 * Frame after preamble:
 *   [SYNC 0x2DD4] [LEN] [SEQ] [PAYLOAD x LEN] [CRC_HI] [CRC_LO]
 */
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "config.h"
#include "timebase.h"
#include "rf_rx.h"

#define RF_RX_OCR       ((F_CPU / (RF_BITRATE * 16UL)) - 1UL)
#define TICKS_SHORT_MIN 4U
#define TICKS_SHORT_MAX 12U
#define TICKS_LONG_MIN  13U
#define TICKS_LONG_MAX  22U

#if RF_RX_OCR > 65535UL
#error "RF_RX_OCR does not fit in 16 bits - check F_CPU / RF_BITRATE"
#endif

enum { ST_IDLE, ST_LEN, ST_SEQ, ST_DATA, ST_CRC_HI, ST_CRC_LO };

static uint8_t  pin_hist;
static uint8_t  last_level;
static uint8_t  ticks;
static uint8_t  half_bit;

static uint16_t sync_reg;
static uint8_t  invert;              /* 1 = receiver output is inverted */
static uint8_t  bit_cnt;
static uint8_t  cur_byte;

static uint8_t  state = ST_IDLE;
static uint8_t  idx;
static uint8_t  len;
static uint8_t  seq;
static uint16_t crc;
static uint16_t rx_crc;
static char     rxbuf[MAX_MSG_LEN];

static uint8_t  has_last_seq;
static uint8_t  last_seq;
static uint32_t last_rx_ms;

static char              msg[MAX_MSG_LEN];
static volatile uint8_t  msg_len;            /* 0 = nothing waiting */

static uint16_t crc16_step(uint16_t acc, uint8_t b)
{
    acc ^= (uint16_t)b << 8;
    for (uint8_t i = 0; i < 8U; i++) {
        if (acc & 0x8000U) {
            acc = (uint16_t)((acc << 1) ^ 0x1021U);
        } else {
            acc = (uint16_t)(acc << 1);
        }
    }
    return acc;
}

static void parser_reset(void)
{
    state    = ST_IDLE;
    sync_reg = 0U;
    bit_cnt  = 0U;
    cur_byte = 0U;
}

static void handle_bit(uint8_t bit)
{
    if (state == ST_IDLE) {
        sync_reg = (uint16_t)((sync_reg << 1) | bit);
        if (sync_reg == RF_SYNC_WORD ||
            sync_reg == (uint16_t)~RF_SYNC_WORD) {
            invert   = (sync_reg == RF_SYNC_WORD) ? 0U : 1U;
            state    = ST_LEN;
            bit_cnt  = 0U;
            cur_byte = 0U;
        }
        return;
    }

    cur_byte = (uint8_t)((cur_byte << 1) | (bit ^ invert));
    bit_cnt++;
    if (bit_cnt < 8U) {
        return;
    }
    bit_cnt = 0U;

    uint8_t b = cur_byte;

    switch (state) {
    case ST_LEN:
        if (b == 0U || b > MAX_MSG_LEN) {
            parser_reset();
        } else {
            len   = b;
            crc   = crc16_step(0xFFFFU, b);
            state = ST_SEQ;
        }
        break;

    case ST_SEQ:
        seq   = b;
        crc   = crc16_step(crc, b);
        idx   = 0U;
        state = ST_DATA;
        break;

    case ST_DATA:
        if (b < MSG_CHAR_MIN || b > MSG_CHAR_MAX) {
            parser_reset();
            break;
        }
        rxbuf[idx++] = (char)b;
        crc = crc16_step(crc, b);
        if (idx == len) {
            state = ST_CRC_HI;
        }
        break;

    case ST_CRC_HI:
        rx_crc = (uint16_t)b << 8;
        state  = ST_CRC_LO;
        break;

    case ST_CRC_LO:
        rx_crc |= b;
        if (rx_crc == crc) {
            uint32_t now = timebase_ms();
            if (!has_last_seq || seq != last_seq ||
                (uint32_t)(now - last_rx_ms) >= RF_DUP_WINDOW_MS) {
                last_seq     = seq;
                has_last_seq = 1U;
                last_rx_ms   = now;
                for (uint8_t i = 0; i < len; i++) {
                    msg[i] = rxbuf[i];
                }
                msg_len = len;               /* publish */
            }
        }
        parser_reset();
        break;

    default:
        parser_reset();
        break;
    }
}

ISR(TIMER1_COMPA_vect)
{
    uint8_t raw = (RF_RX_PINREG & (1 << RF_RX_PIN)) ? 1U : 0U;
    uint8_t level = last_level;

    pin_hist = (uint8_t)(((pin_hist << 1) | raw) & 0x07U);
    if (pin_hist == 0x07U) {
        level = 1U;
    } else if (pin_hist == 0x00U) {
        level = 0U;
    }

    if (ticks < 255U) {
        ticks++;
    }

    if (level == last_level) {
        return;
    }

    uint8_t dt = ticks;
    ticks      = 0U;
    last_level = level;

    if (dt >= TICKS_SHORT_MIN && dt <= TICKS_SHORT_MAX) {
        if (!half_bit) {
            half_bit = 1U;                   /* bit-boundary edge */
            return;
        }
        half_bit = 0U;
        handle_bit((level == 0U) ? 1U : 0U);
    } else if (dt >= TICKS_LONG_MIN && dt <= TICKS_LONG_MAX) {
        if (half_bit) {
            if (state == ST_IDLE) {
                /* A 2T pulse always ends on a true mid-bit edge: re-sync */
                half_bit = 0U;
                sync_reg = 0U;
                handle_bit((level == 0U) ? 1U : 0U);
            } else {
                half_bit = 0U;
                parser_reset();
            }
        } else {
            handle_bit((level == 0U) ? 1U : 0U);
        }
    } else {
        half_bit = 0U;
        parser_reset();
    }
}

void rf_rx_init(void)
{
    RF_RX_DDR  &= ~(1 << RF_RX_PIN);         /* input */
    RF_RX_PORT &= ~(1 << RF_RX_PIN);         /* no pull-up */

    pin_hist     = 0U;
    last_level   = 0U;
    ticks        = 0U;
    half_bit     = 0U;
    has_last_seq = 0U;
    msg_len      = 0U;
    parser_reset();

    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS10);     /* CTC mode, clk/1 */
    OCR1A  = (uint16_t)RF_RX_OCR;
    TCNT1  = 0;
    TIFR   = (1 << OCF1A);
    TIMSK |= (1 << OCIE1A);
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
