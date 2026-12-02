# TX firmware (ATmega32 + FS1000A 433 MHz transmitter)

Sends a message over 433 MHz when you press the button, or when you type a line in a serial terminal.

| Input / output | Pin | Notes |
|---|---|---|
| Push button | PB0 (pin 1) | to GND, internal pull-up, debounced 30 ms |
| Status LED | PB1 (pin 2) | active high, series resistor 330 Ω; lit while sending (+200 ms) |
| Serial RX (from PC) | PD0 (pin 14) | 2400 baud 8N1, finish a line with Enter |
| RF module DATA | PD1 (pin 15) | 1000 bps Manchester ASK/OOK (Timer1); held LOW when idle |

## Files

| File | Purpose |
|---|---|
| `main.c` | main loop only |
| `button.c` | debounced button, one event per press |
| `led.c` | LED driver, `led_off_after()` hold time |
| `serial_rx.c` | interrupt-driven line receiver |
| `radio_tx.c` | Timer1 1000 bps Manchester RF transmitter |
| `packet.c` | frame builder and CRC-16 |
| `timebase.c` | 1 ms tick (Timer0) |

Headers are in `lib/TX/`; every pin and constant is in `lib/TX/config.h`.

## Build

From the project root: `make tx` → `.firmware/Tx_firmware.elf` and `.hex`.
From this folder: `make`, `make flash`, `make clean`.
