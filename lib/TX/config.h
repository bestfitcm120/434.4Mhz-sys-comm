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
/* UART (shared by radio TX on PD1 and serial RX on PD0)               */
/* ------------------------------------------------------------------ */
#define UART_BAUD           2400UL
#define UART_UBRR           ((F_CPU / (16UL * UART_BAUD)) - 1UL)

/* ------------------------------------------------------------------ */
/* Radio frame:                                                        */
/*   PREAMBLE x N | SYNC | LEN | PAYLOAD (LEN bytes) | CHECKSUM         */
/* checksum = (LEN + sum(payload)) % PACKET_CSUM_MOD                   */
/* LEN, payload and checksum can never equal PACKET_SYNC (0x7E).       */
/* ------------------------------------------------------------------ */
#define PACKET_PREAMBLE_BYTE 0xAA
#define PACKET_PREAMBLE_LEN  24     /* ~100 ms of 0xAA lets the receiver settle */
#define PACKET_SYNC          0x7E
#define PACKET_CSUM_MOD      126
#define MAX_MSG_LEN          120     /* must stay <= 125 (0x7D)        */
#define PACKET_MAX_SIZE      (PACKET_PREAMBLE_LEN + 1 + 1 + MAX_MSG_LEN + 1)

/* Characters accepted from the serial terminal (printable ASCII,      */
/* '~' excluded because 0x7E is the sync byte)                         */
#define MSG_CHAR_MIN         0x20
#define MSG_CHAR_MAX         0x7D

/* ------------------------------------------------------------------ */
/* Radio transmitter data pin = UART TXD                               */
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
