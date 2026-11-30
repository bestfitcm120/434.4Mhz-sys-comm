/*
 * led.h  -  "message is being sent" indicator LED (PB1, active high)
 */
#ifndef TX_LED_H
#define TX_LED_H

#include <stdint.h>

/* Configure the pin as output, LED off. */
void led_init(void);

void led_on(void);
void led_off(void);

/* Schedule the LED to turn off 'ms' milliseconds from now.
 * Needs led_update() to be called regularly. */
void led_off_after(uint16_t ms);

/* Call from the main loop to service led_off_after(). */
void led_update(void);

#endif /* TX_LED_H */
