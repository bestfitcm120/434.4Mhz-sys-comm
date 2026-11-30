/*
 * lcd.c  -  HD44780 16x4 LCD, 4-bit mode, write only (RW tied to GND)
 */
#include <util/delay.h>

#include "config.h"
#include "lcd.h"

#define LCD_RS   (1 << LCD_RS_PIN)
#define LCD_E    (1 << LCD_E_PIN)

static const uint8_t row_addr[LCD_ROWS] = {
    LCD_ROW0_ADDR, LCD_ROW1_ADDR, LCD_ROW2_ADDR, LCD_ROW3_ADDR
};

static void lcd_nibble(uint8_t n)
{
    LCD_PORT = (LCD_PORT & ~LCD_DATA_MASK) |
               (uint8_t)((n & 0x0F) << LCD_DATA_SHIFT);
    LCD_PORT |= LCD_E;
    _delay_us(2);
    LCD_PORT &= ~LCD_E;
    _delay_us(60);
}

static void lcd_send(uint8_t v, uint8_t rs)
{
    if (rs) {
        LCD_PORT |= LCD_RS;
    } else {
        LCD_PORT &= ~LCD_RS;
    }
    lcd_nibble(v >> 4);
    lcd_nibble(v & 0x0F);
}

static void lcd_cmd(uint8_t c)
{
    lcd_send(c, 0);
    if (c <= 0x03) {
        _delay_ms(2);              /* clear / home are slow */
    }
}

static void lcd_data(char c)
{
    lcd_send((uint8_t)c, 1);
}

void lcd_init(void)
{
    LCD_DDR  |= LCD_DATA_MASK | LCD_RS | LCD_E;
    LCD_PORT &= ~(LCD_DATA_MASK | LCD_RS | LCD_E);

    _delay_ms(40);                 /* power-up wait */
    lcd_nibble(0x03); _delay_ms(5);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x03); _delay_us(150);
    lcd_nibble(0x02);              /* switch to 4-bit mode */

    lcd_cmd(0x28);                 /* 4-bit, 2/4 line mode, 5x8 font */
    lcd_cmd(0x0C);                 /* display on, cursor off */
    lcd_cmd(0x06);                 /* increment, no shift */
    lcd_cmd(0x01);                 /* clear */
}

void lcd_clear(void)
{
    lcd_cmd(0x01);
}

void lcd_goto(uint8_t row, uint8_t col)
{
    if (row >= LCD_ROWS) row = LCD_ROWS - 1;
    if (col >= LCD_COLS) col = LCD_COLS - 1;
    lcd_cmd(0x80 | (uint8_t)(row_addr[row] + col));
}

void lcd_print_row(uint8_t row, const char *s, uint8_t n)
{
    lcd_goto(row, 0);
    for (uint8_t i = 0; i < LCD_COLS; i++) {
        lcd_data((i < n) ? s[i] : ' ');
    }
}

void lcd_puts(const char *s)
{
    while (*s) {
        lcd_data(*s++);
    }
}
