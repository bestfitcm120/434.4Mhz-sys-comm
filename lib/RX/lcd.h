/*
 * lcd.h  -  HD44780 16x4 character LCD driver (4-bit mode, write only)
 */
#ifndef RX_LCD_H
#define RX_LCD_H

#include <stdint.h>

void lcd_init(void);
void lcd_clear(void);

/* Move the cursor. row = 0..3, col = 0..15 */
void lcd_goto(uint8_t row, uint8_t col);

/* Print exactly LCD_COLS characters on 'row' starting at column 0.
 * Characters are taken from 's' for up to 'n' bytes; the rest of the
 * row is filled with spaces. */
void lcd_print_row(uint8_t row, const char *s, uint8_t n);

/* Print a zero-terminated string at the cursor. */
void lcd_puts(const char *s);

#endif /* RX_LCD_H */
