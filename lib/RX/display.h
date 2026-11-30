/*
 * display.h  -  message viewer for the 16x4 LCD
 *
 *  - A message of up to 64 characters (4 rows x 16) is shown for
 *    DISPLAY_VIEW_MS (5 s), then the screen returns to the idle text.
 *  - A longer message is shown one page (4 rows) at a time and scrolls
 *    up one row every DISPLAY_SCROLL_STEP_MS until the end is visible.
 *    It stays on the last page for DISPLAY_END_HOLD_MS, then the screen
 *    returns to idle.
 *  - A new message replaces the one on screen immediately.
 *
 * Text is wrapped every 16 characters (hard wrap, no word breaking).
 */
#ifndef RX_DISPLAY_H
#define RX_DISPLAY_H

#include <stdint.h>

/* Show the idle screen. Call after lcd_init(). */
void display_init(void);

/* Start showing a new message (copied internally). */
void display_show(const char *msg, uint8_t len);

/* Call from the main loop: drives scrolling and the return to idle. */
void display_update(void);

#endif /* RX_DISPLAY_H */
