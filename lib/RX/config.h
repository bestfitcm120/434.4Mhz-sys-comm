/*
 * config.h  -  RX firmware configuration (ATmega32 + RF receiver + 16x4 LCD)
 */
#ifndef RX_CONFIG_H
#define RX_CONFIG_H

#include <avr/io.h>

#ifndef F_CPU
#define F_CPU 8000000UL
#endif

/* ------------------------------------------------------------------ */
/* UART: receiver DATA pin -> RXD (PD0)                                */
/* ------------------------------------------------------------------ */
#define UART_BAUD            2400UL
#define UART_UBRR            ((F_CPU / (16UL * UART_BAUD)) - 1UL)

/* ------------------------------------------------------------------ */
/* Radio frame (must match the transmitter)                            */
/*   PREAMBLE x N | SYNC | LEN | PAYLOAD | CHECKSUM                    */
/* checksum = (LEN + sum(payload)) % PACKET_CSUM_MOD                   */
/* ------------------------------------------------------------------ */
#define PACKET_SYNC          0x7E
#define PACKET_CSUM_MOD      126
#define MAX_MSG_LEN          120     /* must stay <= 125 (0x7D)        */
#define MSG_CHAR_MIN         0x20
#define MSG_CHAR_MAX         0x7D

/* ------------------------------------------------------------------ */
/* LCD 16x4 (HD44780), 4-bit mode, RW tied to GND                      */
/*   RS = PA0   E = PA1   D4..D7 = PA4..PA7                            */
/* ------------------------------------------------------------------ */
#define LCD_DDR              DDRA
#define LCD_PORT             PORTA
#define LCD_RS_PIN           PA0
#define LCD_E_PIN            PA1
#define LCD_DATA_SHIFT       4          /* D4 is on PA4                */
#define LCD_DATA_MASK        0xF0
#define LCD_COLS             16
#define LCD_ROWS             4
#define LCD_CHARS            (LCD_COLS * LCD_ROWS)

/* DDRAM start address of each row on a 16x4 HD44780                   */
#define LCD_ROW0_ADDR        0x00
#define LCD_ROW1_ADDR        0x40
#define LCD_ROW2_ADDR        0x10
#define LCD_ROW3_ADDR        0x50

/* ------------------------------------------------------------------ */
/* Message display behaviour                                           */
/* ------------------------------------------------------------------ */
#define DISPLAY_VIEW_MS      5000UL     /* message that fits: shown 5 s     */
#define DISPLAY_SCROLL_HOLD_MS 2000UL   /* long message: first page hold    */
#define DISPLAY_SCROLL_STEP_MS 1000UL   /* long message: time per row scroll*/
#define DISPLAY_END_HOLD_MS  3000UL     /* long message: last page hold     */

#define IDLE_LINE0           "Waiting for RF.."

#endif /* RX_CONFIG_H */
