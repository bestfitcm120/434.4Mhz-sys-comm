/*
 * main.c  -  ATmega32 433 MHz TRANSMITTER
 *
 *   Push button (PB0)  ->  sends HARDCODED_MSG
 *   Serial terminal    ->  sends whatever line you type (Enter to send)
 *   LED (PB1)          ->  lit while a message is being sent
 *
 * All hardware details live in the modules (button, led, radio_tx,
 * serial_rx, timebase, packet). This file only contains the main loop.
 */
#include <avr/interrupt.h>
#include <stdint.h>

#include "config.h"
#include "timebase.h"
#include "button.h"
#include "led.h"
#include "serial_rx.h"
#include "radio_tx.h"

/* Compile-time check that works on old compilers (no C11 _Static_assert):
 * the array size becomes negative, and compilation fails, if the message
 * is longer than MAX_MSG_LEN. */
typedef char hardcoded_msg_too_long[(sizeof(HARDCODED_MSG) - 1 <= MAX_MSG_LEN) ? 1 : -1];

static void transmit(const char *msg, uint8_t len)
{
    led_on();
    radio_tx_send(msg, len);
    led_off_after(LED_HOLD_MS);
}

int main(void)
{
    char    typed[MAX_MSG_LEN];
    uint8_t typed_len;

    timebase_init();
    led_init();
    button_init();
    radio_tx_init();
    serial_rx_init();
    sei();

    for (;;) {
        if (button_pressed()) {
            transmit(HARDCODED_MSG, sizeof(HARDCODED_MSG) - 1);
        }

        typed_len = serial_rx_take(typed);
        if (typed_len) {
            transmit(typed, typed_len);
        }

        led_update();
    }
}