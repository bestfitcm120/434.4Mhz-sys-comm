/*
 * config.h  -  TX firmware configuration (ATmega32 + FS1000A 433 MHz TX)
 *
 * Every pin, timing value and protocol constant for the transmitter lives
 * here. Change a value here and every module picks it up.
 */
#ifndef TX_CONFIG_H
#define TX_CONFIG_H

#include <avr/io.h>

/* ------------------------------------------------------------------ */
/* CPU clock (the root makefile also passes -DF_CPU=...)               */
/* ------------------------------------------------------------------ */
#ifndef F_CPU
#define F_CPU 8000000UL
#endif

/* ------------------------------------------------------------------ */
/* Hard-coded message sent by the push button                          */
/* ------------------------------------------------------------------ */
#define HARDCODED_MSG       "Hello from Cairo"

/* ------------------------------------------------------------------ */
/* PC serial terminal RX on PD0 (hardware UART, independent of RF)    */
/* ------------------------------------------------------------------ */
#define UART_BAUD           2400UL
#define UART_UBRR           ((F_CPU / (16UL * UART_BAUD)) - 1UL)

/* ------------------------------------------------------------------ */
/* 433 MHz ASK/OOK Manchester link (Timer1 -> PD1)                    */
/*   PREAMBLE (4 x 0xFF + 2 x 0xAA) | SYNC (0x2DD4) | LEN | SEQ |     */
/*   PAYLOAD (LEN bytes) | CRC-16 (HI, LO)                            */
/* ------------------------------------------------------------------ */
#define RF_BITRATE           1000UL  /* 1000 bps -> 500 us half-bit   */
#define RF_PREAMBLE_ONES_LEN 12       /* 32 cycles of 1 kHz tone       */
#define RF_PREAMBLE_ALT_LEN  2       /* 0xAA phase-lock bytes         */
#define RF_SYNC_HI           0x2DU
#define RF_SYNC_LO           0xD4U
#define RF_TX_REPEATS        2       /* transmit each frame twice     */
#define RF_REPEAT_GAP_MS     20      /* silent gap between repeats    */

#define MAX_MSG_LEN          120
#define PACKET_MAX_SIZE      (RF_PREAMBLE_ONES_LEN + RF_PREAMBLE_ALT_LEN + 2 + 1 + 1 + MAX_MSG_LEN + 2)

/* Characters accepted from the serial terminal (printable ASCII)     */
#define MSG_CHAR_MIN         0x20
#define MSG_CHAR_MAX         0x7E

/* ------------------------------------------------------------------ */
/* Radio transmitter data pin = PD1 (plain GPIO driven by Timer1)     */
/* ------------------------------------------------------------------ */
#define RADIO_TX_DDR        DDRD
#define RADIO_TX_PORT       PORTD
#define RADIO_TX_PIN        PD1

/* ------------------------------------------------------------------ */
/* Push button: PB0 to GND, internal pull-up, active LOW               */
/* ------------------------------------------------------------------ */
#define BUTTON_DDR          DDRB
#define BUTTON_PORT         PORTB
#define BUTTON_PINREG       PINB
#define BUTTON_PIN          PB0
#define BUTTON_DEBOUNCE_MS  30
#define BUTTON_SEND_ON_RELEASE 1     /* 1 = send when released, 0 = when pressed down */

/* ------------------------------------------------------------------ */
/* Status LED: PB1 -> resistor -> LED -> GND, active HIGH              */
/* ------------------------------------------------------------------ */
#define LED_DDR             DDRB
#define LED_PORT            PORTB
#define LED_PIN             PB1
#define LED_HOLD_MS         200      /* keep LED on this long after TX */

#endif /* TX_CONFIG_H */
