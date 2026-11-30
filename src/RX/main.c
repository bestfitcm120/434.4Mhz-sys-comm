/*
 * main.c  -  ATmega32 433 MHz RECEIVER + 16x4 LCD
 *
 * Receives framed messages from the transmitter and shows each one on the
 * LCD for 5 seconds, auto-scrolling if it does not fit on the screen.
 */
#include <avr/interrupt.h>
#include <stdint.h>

#include "config.h"
#include "timebase.h"
#include "lcd.h"
#include "rf_rx.h"
#include "display.h"

int main(void)
{
    char    msg[MAX_MSG_LEN + 1];
    uint8_t len;

    timebase_init();
    lcd_init();
    display_init();
    rf_rx_init();
    sei();

    for (;;) {
        len = rf_rx_take(msg);
        if (len) {
            display_show(msg, len);
        }
        display_update();
    }
}
