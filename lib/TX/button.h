/*
 * button.h  -  debounced push button (PB0, active low)
 */
#ifndef TX_BUTTON_H
#define TX_BUTTON_H

#include <stdint.h>

/* Configure the pin as input with pull-up. */
void button_init(void);

/* Call often from the main loop.
 * Returns 1 exactly once per press (on the debounced falling edge),
 * 0 otherwise. Holding the button does not repeat. */
uint8_t button_pressed(void);

#endif /* TX_BUTTON_H */
