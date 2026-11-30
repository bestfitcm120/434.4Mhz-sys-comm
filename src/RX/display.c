/*
 * display.c  -  message viewer with auto-scroll for the 16x4 LCD
 *
 * The message is split into rows of LCD_COLS characters. A "page" is
 * LCD_ROWS consecutive rows starting at 'top_row'.
 *
 *   rows <= 4  : show page 0 for DISPLAY_VIEW_MS, then idle
 *   rows  > 4  : show page 0 for DISPLAY_SCROLL_HOLD_MS, then move
 *                top_row down by 1 every DISPLAY_SCROLL_STEP_MS until the
 *                last row is on screen, hold DISPLAY_END_HOLD_MS, then idle
 */
#include <string.h>

#include "config.h"
#include "timebase.h"
#include "lcd.h"
#include "display.h"

typedef enum { D_IDLE, D_STATIC, D_HOLD_START, D_SCROLL, D_HOLD_END } dstate_t;

static dstate_t state = D_IDLE;
static char     text[MAX_MSG_LEN];
static uint8_t  text_len;
static uint8_t  total_rows;
static uint8_t  top_row;
static uint32_t deadline;

static void draw_idle(void)
{
    lcd_clear();
    lcd_print_row(0, IDLE_LINE0, (uint8_t)strlen(IDLE_LINE0));
}

static void draw_page(void)
{
    for (uint8_t r = 0; r < LCD_ROWS; r++) {
        uint8_t src_row = top_row + r;
        if (src_row < total_rows) {
            uint8_t start = (uint8_t)(src_row * LCD_COLS);
            uint8_t n     = text_len - start;
            if (n > LCD_COLS) n = LCD_COLS;
            lcd_print_row(r, &text[start], n);
        } else {
            lcd_print_row(r, "", 0);
        }
    }
}

static uint8_t expired(void)
{
    return (int32_t)(timebase_ms() - deadline) >= 0;
}

void display_init(void)
{
    state = D_IDLE;
    draw_idle();
}

void display_show(const char *msg, uint8_t len)
{
    if (len == 0) return;
    if (len > MAX_MSG_LEN) len = MAX_MSG_LEN;

    memcpy(text, msg, len);
    text_len   = len;
    total_rows = (uint8_t)((len + LCD_COLS - 1) / LCD_COLS);
    top_row    = 0;

    lcd_clear();
    draw_page();

    if (total_rows <= LCD_ROWS) {
        state    = D_STATIC;
        deadline = timebase_ms() + DISPLAY_VIEW_MS;
    } else {
        state    = D_HOLD_START;
        deadline = timebase_ms() + DISPLAY_SCROLL_HOLD_MS;
    }
}

void display_update(void)
{
    switch (state) {
    case D_IDLE:
        break;

    case D_STATIC:
        if (expired()) {
            draw_idle();
            state = D_IDLE;
        }
        break;

    case D_HOLD_START:
        if (expired()) {
            state = D_SCROLL;
            deadline = timebase_ms();      /* scroll immediately */
        }
        break;

    case D_SCROLL:
        if (expired()) {
            top_row++;
            draw_page();
            if (top_row + LCD_ROWS >= total_rows) {
                state    = D_HOLD_END;
                deadline = timebase_ms() + DISPLAY_END_HOLD_MS;
            } else {
                deadline = timebase_ms() + DISPLAY_SCROLL_STEP_MS;
            }
        }
        break;

    case D_HOLD_END:
        if (expired()) {
            draw_idle();
            state = D_IDLE;
        }
        break;
    }
}
