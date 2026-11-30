/*
 * button.c  -  push button on PB0 (active low, internal pull-up)
 *
 * A press is LATCHED the instant the pin first reads LOW, so even a very
 * short tap is never missed. The debounce time is used only to decide that
 * the button has really been released (pin HIGH for BUTTON_DEBOUNCE_MS),
 * which also swallows contact bounce on the way down and on the way up.
 *
 * One event is reported per press:
 *   BUTTON_SEND_ON_RELEASE = 1 : when the button is let go (default)
 *   BUTTON_SEND_ON_RELEASE = 0 : the moment it is pressed down
 * Holding the button never repeats the event.
 */
#include "config.h"
#include "timebase.h"
#include "button.h"

static uint8_t  latched;              /* 1 = a press is in progress */
static uint8_t  last_raw = 1;
static uint32_t t_high;               /* when the pin last went HIGH */

void button_init(void)
{
    BUTTON_DDR  &= ~(1 << BUTTON_PIN);   /* input            */
    BUTTON_PORT |=  (1 << BUTTON_PIN);   /* internal pull-up */
    latched  = 0;
    last_raw = 1;
}

uint8_t button_pressed(void)
{
    uint8_t  raw = (BUTTON_PINREG & (1 << BUTTON_PIN)) ? 1 : 0;
    uint32_t now = timebase_ms();
    uint8_t  event = 0;

    if (raw == 0) {
        if (!latched) {                  /* first LOW sample = press */
            latched = 1;
#if !BUTTON_SEND_ON_RELEASE
            event = 1;
#endif
        }
    } else if (latched) {
        if (last_raw == 0) {
            t_high = now;                /* just went HIGH: start timing */
        } else if ((uint32_t)(now - t_high) >= BUTTON_DEBOUNCE_MS) {
            latched = 0;                 /* stayed HIGH long enough = released */
#if BUTTON_SEND_ON_RELEASE
            event = 1;
#endif
        }
    }

    last_raw = raw;
    return event;
}
