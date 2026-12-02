/*
 * radio_tx.c  -  433 MHz Manchester ASK/OOK transmitter driver (PD1)
 *
 * Uses Timer1 in CTC mode at 2 * RF_BITRATE (2000 Hz -> 500 us half-bit)
 * to drive PD1 as a plain GPIO output. The hardware UART is left untouched
 * for PC serial reception on PD0.
 *
 * Manchester convention (MSB-first):
 *   bit '1' -> HIGH for 1T, then LOW for 1T
 *   bit '0' -> LOW  for 1T, then HIGH for 1T
 */
#include <avr/io.h>
#include <avr/interrupt.h>

#include "config.h"
#include "packet.h"
#include "timebase.h"
#include "radio_tx.h"

#define RF_TX_OCR ((F_CPU / (8UL * 2UL * RF_BITRATE)) - 1UL)

#if RF_TX_OCR > 65535UL
#error "RF_TX_OCR does not fit in 16 bits - check F_CPU / RF_BITRATE"
#endif

static uint8_t           frame[PACKET_MAX_SIZE];
static volatile uint8_t  tx_len;
static volatile uint8_t  tx_idx;
static volatile uint8_t  tx_mask;
static volatile uint8_t  tx_second_half;
static volatile uint8_t  tx_busy;

static void tx_pin_set(uint8_t high)
{
    if (high) {
        RADIO_TX_PORT |= (1 << RADIO_TX_PIN);
    } else {
        RADIO_TX_PORT &= ~(1 << RADIO_TX_PIN);
    }
}

ISR(TIMER1_COMPA_vect)
{
    if (tx_idx >= tx_len) {
        tx_pin_set(0);
        TIMSK &= ~(1 << OCIE1A);
        tx_busy = 0;
        return;
    }

    uint8_t bit = (frame[tx_idx] & tx_mask) ? 1U : 0U;

    if (!tx_second_half) {
        tx_pin_set(bit);
        tx_second_half = 1U;
    } else {
        tx_pin_set(!bit);
        tx_second_half = 0U;
        tx_mask >>= 1;
        if (tx_mask == 0U) {
            tx_mask = 0x80U;
            tx_idx++;
        }
    }
}

void radio_tx_init(void)
{
    RADIO_TX_DDR  |=  (1 << RADIO_TX_PIN);
    RADIO_TX_PORT &= ~(1 << RADIO_TX_PIN);   /* idle LOW = no carrier */

    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11);     /* CTC mode, clk/8 */
    OCR1A  = (uint16_t)RF_TX_OCR;
    TIMSK &= ~(1 << OCIE1A);
    tx_busy = 0;
}

void radio_tx_send(const char *msg, uint8_t len)
{
    static uint8_t tx_seq = 0;
    uint8_t n;

    if (len == 0U) {
        return;
    }

    tx_seq++;
    n = packet_build(frame, tx_seq, msg, len);
    if (n == 0U) {
        return;
    }

    for (uint8_t r = 0; r < RF_TX_REPEATS; r++) {
        tx_len         = n;
        tx_idx         = 0U;
        tx_mask        = 0x80U;
        tx_second_half = 0U;
        tx_busy        = 1U;

        TCNT1 = 0;
        TIFR  = (1 << OCF1A);
        TIMSK |= (1 << OCIE1A);

        while (tx_busy) {
            ;
        }

        if ((uint8_t)(r + 1U) < RF_TX_REPEATS) {
            uint32_t t0 = timebase_ms();
            while ((uint32_t)(timebase_ms() - t0) < RF_REPEAT_GAP_MS) {
                ;
            }
        }
    }
}
