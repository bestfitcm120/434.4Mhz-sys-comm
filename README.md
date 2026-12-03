# 434.4 MHz Wireless System Communication

A two-node, one-way wireless text-messaging project built around **ATmega32** microcontrollers and low-cost ASK/OOK radio modules in the 433/434 MHz band. The transmitter accepts a short message from a push button or a serial terminal, frames and Manchester-encodes it, then sends it over the air. The receiver decodes and validates the frame and displays the message on a 16×4 HD44780-compatible LCD.

> **Frequency note:** The repository and firmware refer to 433 MHz modules, while the project name says 434.4 MHz. The actual carrier frequency is set by the RF modules used. Check their labels and applicable local regulations. The TX and RX modules must operate on compatible frequencies and modulation.

## Contents

- [Project concept](#project-concept)
- [System overview](#system-overview)
- [Hardware and pinout](#hardware-and-pinout)
- [Message protocol](#message-protocol)
- [Firmware documentation](#firmware-documentation)
- [Build and flash](#build-and-flash)
- [Run the system](#run-the-system)
- [Configuration](#configuration)
- [Repository layout](#repository-layout)
- [Troubleshooting and safety](#troubleshooting-and-safety)

## Project concept

The project demonstrates a simple, self-contained wireless text link without a dedicated radio transceiver IC or operating system:

1. A user creates a message by pressing the TX button, which sends the configured example message, or entering a line in a serial terminal.
2. The TX firmware builds a packet containing a preamble, synchronization word, message length, sequence number, payload, and CRC-16.
3. A timer-driven transmitter sends the packet using Manchester coding over an ASK/OOK RF module.
4. The RX firmware samples the receiver's digital data output, synchronizes to the frame, checks its length and CRC, and filters duplicate retransmissions.
5. A valid message is shown on the 16×4 LCD. Long messages scroll; short messages remain visible for a configured interval.

This is a basic, unencrypted, unacknowledged, one-way demonstration link. CRC detects many transmission errors but does not provide authentication, privacy, guaranteed delivery, or correction of corrupted data.

## System overview

| Node | Controller | Inputs | Outputs |
|---|---|---|---|
| Transmitter (TX) | ATmega32, default 8 MHz | Push button; PC serial terminal on hardware UART RX | 433/434 MHz ASK/OOK module; status LED |
| Receiver (RX) | ATmega32, default 8 MHz | ASK/OOK receiver digital DATA output | 16×4 HD44780-compatible LCD in 4-bit mode |

Both firmwares are built separately. The default bit rate is 1000 bit/s; the TX sends each frame twice with a short gap to improve the chance of reception. The RX suppresses a repeated sequence number within its duplicate-detection window.

## Hardware and pinout

Pin numbers below are **ATmega32 40-pin DIP package pin numbers**. Port names remain useful for boards or packages using a different label. Always verify the ATmega32 datasheet and board schematic before wiring.

### Transmitter pinout

| ATmega32 signal | DIP pin | Connect to | Notes |
|---|---:|---|---|
| PB0 | 1 | Push button to GND | Active-low input with the internal pull-up enabled; 30 ms debounce. Sending occurs on release by default. |
| PB1 | 2 | Series resistor → LED → GND | TX activity indicator, active high. A suitable series resistor is required. |
| PD0 / RXD | 14 | USB-to-serial adapter TX | Hardware UART input, 2400 baud, 8-N-1. Connect the adapter ground to circuit ground. |
| PD1 | 15 | RF transmitter DATA | Timer-driven Manchester data output; held low while idle. |
| VCC and GND | Board-dependent | Regulated MCU and module supplies | Verify component voltage requirements and provide suitable decoupling. |

### Receiver pinout

| ATmega32 signal | DIP pin | Connect to | Notes |
|---|---:|---|---|
| PD0 | 14 | RF receiver DATA | Digital data output sampled by the RX firmware. |
| PA0 | 40 | LCD RS | LCD register select. |
| PA1 | 39 | LCD E | LCD enable. |
| PA4 | 36 | LCD D4 | LCD 4-bit data bus. |
| PA5 | 35 | LCD D5 | LCD 4-bit data bus. |
| PA6 | 34 | LCD D6 | LCD 4-bit data bus. |
| PA7 | 33 | LCD D7 | LCD 4-bit data bus. |
| LCD RW | — | GND | Write-only LCD connection. |
| VCC and GND | Board-dependent | Regulated MCU, LCD, and module supplies | Verify component voltage requirements and provide suitable decoupling. |

The RF modules' VCC, GND, DATA, and antenna connections vary by module and must follow the module datasheet. TX and RX circuits should share no direct wire; wireless communication and a suitable antenna provide the link. The transmitting and receiving modules must have a compatible carrier frequency and modulation format.

Pin assignments and timing constants are defined in [`lib/TX/config.h`](lib/TX/config.h) and [`lib/RX/config.h`](lib/RX/config.h).

## Message protocol

The transmitter emits the following byte sequence, most-significant bit first and Manchester-encoded:

```text
[preamble] [sync: 0x2D 0xD4] [length] [sequence]
[payload: length bytes] [CRC high] [CRC low]
```

- The default preamble is twelve `0xFF` bytes followed by two `0xAA` bytes.
- The 16-bit sync word marks the start of the packet fields.
- `length` is the payload size in bytes. The firmware supports 120 printable ASCII characters (`0x20`–`0x7E`) at maximum.
- `sequence` identifies a frame and allows the receiver to suppress the second copy sent by the transmitter.
- CRC is **CRC-16/CCITT-FALSE** (polynomial `0x1021`, initial value `0xFFFF`) over `length`, `sequence`, and payload. The CRC is transmitted high byte first.
- The default RF bit rate is 1000 bit/s (500 μs per Manchester half-bit).

This framing is a project-specific protocol: it is not a standard or secure radio protocol. Both ends must use compatible settings.

## Firmware documentation

### Transmitter

The TX main loop services the button and completed serial lines, then passes messages to the radio transmitter. See [`src/TX/README.md`](src/TX/README.md) for a concise firmware-specific pinout.

| Source | Responsibility |
|---|---|
| `src/TX/main.c` | Initializes modules and coordinates button/serial input, transmit requests, and LED updates. |
| `src/TX/button.c` | Debounces PB0 and reports a button event. |
| `src/TX/serial_rx.c` | Receives a serial line using the hardware UART and provides the completed message to the main loop. |
| `src/TX/packet.c` | Builds the frame and calculates CRC-16/CCITT-FALSE. |
| `src/TX/radio_tx.c` | Drives the RF DATA pin with timer-driven Manchester-coded frame data and repeat timing. |
| `src/TX/led.c` | Controls the PB1 send indicator and post-send hold time. |
| `src/TX/timebase.c` | Provides the millisecond time base used by debounce and LED timing. |
| `lib/TX/*.h` | TX module interfaces and shared hardware/protocol configuration. |

### Receiver

The RX main loop takes each newly decoded message and gives it to the display state machine. See [`src/RX/README.md`](src/RX/README.md) for a concise firmware-specific pinout.

| Source | Responsibility |
|---|---|
| `src/RX/main.c` | Initializes the LCD, display, time base, and RF receiver; moves received messages to the display. |
| `src/RX/rf_rx.c` | Samples RF DATA, detects and parses frames, validates length and CRC, and suppresses duplicates. |
| `src/RX/display.c` | Displays received messages and scrolls messages that exceed the 16×4 view. |
| `src/RX/lcd.c` | HD44780-compatible LCD driver using a 4-bit, write-only connection. |
| `src/RX/timebase.c` | Provides the millisecond time base for display timing. |
| `lib/RX/*.h` | RX module interfaces and shared hardware/protocol configuration. |

## Build and flash

### Requirements

- AVR GCC toolchain: `avr-gcc`, `avr-libc`, `avr-size`, and `avr-objcopy`
- GNU Make
- `avrdude` and a compatible programmer, defaulting to `usbasp`

On Debian/Ubuntu:

```bash
sudo apt install gcc-avr avr-libc avrdude make
```

### Build

From the repository root:

```bash
make
```

Build one node only:

```bash
make tx
make rx
```

Generated firmware is placed in `.firmware/`:

- `.firmware/Tx_firmware.elf` and `.firmware/Tx_firmware.hex`
- `.firmware/Rx_firmware.elf` and `.firmware/Rx_firmware.hex`

Useful targets:

```bash
make size       # report program/data memory usage
make clean      # remove generated output
make clean-tx   # clean only TX output
make clean-rx   # clean only RX output
```

The default MCU is `atmega32` and the default clock is `8 MHz`. Override the clock consistently with the actual crystal or oscillator:

```bash
make F_CPU=16000000UL
```

### Flash

```bash
make flash-tx
make flash-rx
```

For a different `avrdude` programmer identifier:

```bash
make flash-tx PROGRAMMER=your-programmer
make flash-rx PROGRAMMER=your-programmer
```

The repository also includes `platformio.ini` for PlatformIO development.

## Run the system

1. Assemble and power the TX and RX circuits, verifying every component's voltage requirements.
2. Program the receiver with `.firmware/Rx_firmware.hex` and the transmitter with `.firmware/Tx_firmware.hex`.
3. Connect compatible RF modules to TX PD1 and RX PD0. Ensure compatible frequency and modulation settings.
4. Press and release the TX button to send `Hello from Cairo`.
5. Alternatively, connect a USB-to-serial adapter to TX PD0 and GND and open a terminal at **2400 baud, 8-N-1**. Type printable text and press Enter.
6. A valid message appears on the LCD. Messages longer than the LCD capacity scroll automatically.

Change `HARDCODED_MSG` in `lib/TX/config.h` to customize the button message.

## Configuration

| Setting | Location | Default |
|---|---|---:|
| MCU clock | Root `makefile`, `F_CPU` | 8 MHz |
| Serial terminal baud | `lib/TX/config.h`, `UART_BAUD` | 2400 |
| Maximum message length | TX and RX `config.h` | 120 bytes |
| RF bit rate | TX and RX `config.h`, `RF_BITRATE` | 1000 bit/s |
| TX preamble and sync | `lib/TX/config.h` | 12 × `0xFF`, 2 × `0xAA`, sync `0x2DD4` |
| Number of TX sends | `lib/TX/config.h`, `RF_TX_REPEATS` | 2 |
| TX repeat gap | `lib/TX/config.h`, `RF_REPEAT_GAP_MS` | 20 ms |
| Button debounce | `lib/TX/config.h`, `BUTTON_DEBOUNCE_MS` | 30 ms |
| LCD message view duration | `lib/RX/config.h`, `DISPLAY_VIEW_MS` | 5000 ms |

Keep protocol-related TX/RX settings synchronized when changing them. Ensure the physical circuit matches every pin or timing change in `config.h`.

## Repository layout

```text
.
├── 433Mhz comm.html       # Browser-based project reference/documentation
├── datasheet/             # Component reference material
├── lib/
│   ├── TX/                # TX headers and configuration
│   └── RX/                # RX headers and configuration
├── src/
│   ├── TX/                # Transmitter C modules and README
│   └── RX/                # Receiver C modules and README
├── .firmware/             # Generated ELF/HEX and build intermediates
├── makefile               # AVR build, clean, size, and flash targets
├── platformio.ini         # PlatformIO environment configuration
└── sys comm.pdsprj        # Proteus circuit project
```

## Troubleshooting and safety

- **No message appears:** verify power, TX/RX DATA pins, ground connections, module compatibility, and matching RF settings.
- **Serial text is garbled or missing:** confirm PD0/RXD receives the adapter TX signal, both grounds are connected, and the terminal is set to 2400 baud 8-N-1.
- **Unreliable range:** inspect antenna placement, supply stability, interference, and local RF restrictions.
- **LCD is blank or garbled:** check LCD power and contrast, RW-to-GND, RS/E/D4–D7 wiring, and the configured MCU clock.
- **Power and RF:** follow component datasheets. Use an appropriate antenna and comply with radio-frequency regulations and permitted transmit power in your location.

For additional circuit context, see [`433Mhz comm.html`](433Mhz%20comm.html), the Proteus project, and the material in `datasheet/`.
