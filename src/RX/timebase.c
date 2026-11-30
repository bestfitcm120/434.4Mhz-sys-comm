/*
 * timebase.c  -  1 ms system tick using Timer0 in CTC mode
 * F_CPU / 64 / (OCR0 + 1) = 1000 Hz  (8 MHz: OCR0 = 124)
 */
#include <avr/interrupt.h>
#include <util/atomic.h>

#include "config.h"
#include "timebase.h"

#define TIMER0_PRESCALER   64UL
#define TIMER0_OCR         ((F_CPU / TIMER0_PRESCALER / 1000UL) - 1UL)

#if TIMER0_OCR > 255
#error "TIMER0_OCR does not fit in 8 bits - check F_CPU / prescaler"
#endif

static volatile uint32_t ticks_ms;

ISR(TIMER0_COMP_vect)
{
    ticks_ms++;
}

void timebase_init(void)
{
    TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00);   /* CTC, clk/64 */
    OCR0  = (uint8_t)TIMER0_OCR;
    TIMSK |= (1 << OCIE0);
}

uint32_t timebase_ms(void)
{
    uint32_t t;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        t = ticks_ms;
    }
    return t;
}
