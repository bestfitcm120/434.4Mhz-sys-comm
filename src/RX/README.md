# RX firmware (ATmega32 + 433 MHz receiver + 16x4 LCD)

Receives framed messages and shows each one on the LCD for 5 seconds. Messages longer than 64 characters scroll automatically.

| Signal | Pin |
|---|---|
| RF receiver DATA | PD0 (pin 14, sampled by Timer1) |
| LCD RS | PA0 (pin 40) |
| LCD E | PA1 (pin 39) |
| LCD D4–D7 | PA4–PA7 (pins 36–33) |
| LCD RW | GND |

## Files

| File | Purpose |
|---|---|
| `main.c` | main loop only |
| `rf_rx.c` | Timer1 16x Manchester sampler + CRC-16 frame parser |
| `lcd.c` | HD44780 4-bit driver |
| `display.c` | 5 s viewer and auto-scroll state machine |
| `timebase.c` | 1 ms tick (Timer0) |

Headers are in `lib/RX/`; every pin and timing value is in `lib/RX/config.h`.

## Build

From the project root: `make rx` → `.firmware/Rx_firmware.elf` and `.hex`.
From this folder: `make`, `make flash`, `make clean`.
