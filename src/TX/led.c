/*
 * led.c  -  "sending" indicator LED on PB1 (active high)
 *
 * The LED is switched on before a frame goes out. A frame only takes
 * about 0.1 s, so led_off_after() keeps it lit a little longer
 * (LED_HOLD_MS) to make it clearly visible.
 */
#include "config.h"
#include "timebase.h"
#include "led.h"

static uint8_t  off_pending;
static uint32_t off_at;

void led_init(void)
{
    LED_DDR  |= (1 << LED_PIN);
    LED_PORT &= ~(1 << LED_PIN);
    off_pending = 0;
}

void led_on(void)
{
    off_pending = 0;
    LED_PORT |= (1 << LED_PIN);
}

void led_off(void)
{
    off_pending = 0;
    LED_PORT &= ~(1 << LED_PIN);
}

void led_off_after(uint16_t ms)
{
    off_at      = timebase_ms() + ms;
    off_pending = 1;
}

void led_update(void)
{
    if (off_pending && (int32_t)(timebase_ms() - off_at) >= 0) {
        led_off();
    }
}
