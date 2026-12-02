# 434.4 MHz Wireless System Communication

A paired transmitter/receiver system for sending short text messages over 433 MHz RF using ATmega32 microcontrollers.

- **Transmitter:** sends messages from a push button or serial terminal.
- **Receiver:** receives framed messages and displays them on a 16x4 LCD.
- **Protocol:** UART-based RF output/input with packet framing and checksum validation.

## Hardware

| Side | MCU | RF module | Display / input |
|---|---|---|---|
| TX | ATmega32, 8 MHz | FS1000A-style 433 MHz transmitter | Push button, status LED, serial terminal |
| RX | ATmega32, 8 MHz | 433 MHz RF receiver | 16x4 HD44780-compatible LCD |

Default pin assignments and timing values are kept in:

- `lib/TX/config.h`
- `lib/RX/config.h`

For detailed firmware pinouts and behavior, see:

- [TX firmware](src/TX/README.md)
- [RX firmware](src/RX/README.md)

## Requirements

- AVR GCC toolchain
- `avr-libc`
- `avr-size`
- `avr-objcopy`
- `avrdude` for flashing
- A USBASP-compatible programmer (or another programmer supported by `avrdude`)

For Linux, AVR tools may be installed from the system package manager. For example:

```bash
sudo apt install gcc-avr avr-libc avrdude
```

## Build

Build both firmware images from the project root:

```bash
make
```

Build one side only:

```bash
make tx
make rx
```

Output files are written to `.firmware/`:

- `Tx_firmware.elf` and `Tx_firmware.hex`
- `Rx_firmware.elf` and `Rx_firmware.hex`

Print firmware memory usage:

```bash
make size
```

The default clock is `8 MHz`. It can be overridden at build time:

```bash
make F_CPU=16000000UL
```

## Flash

The default programmer is `usbasp`:

```bash
make flash-tx
make flash-rx
```

Select another programmer when needed:

```bash
make flash-tx PROGRAMMER=your-programmer
make flash-rx PROGRAMMER=your-programmer
```

## PlatformIO

The repository also includes `platformio.ini` for an ATmega32 Arduino-framework environment. PlatformIO support is configured for:

- Platform: `atmelavr`
- Board: `ATmega32`
- CPU frequency: 8 MHz

## Operation

1. Build and flash `Rx_firmware.hex` to the receiver ATmega32.
2. Build and flash `Tx_firmware.hex` to the transmitter ATmega32.
3. Connect matching RF, power, ground, and antenna arrangements to both boards.
4. Send text by pressing the transmitter button or typing a line in the serial terminal.
5. The receiver validates the frame and displays the message on the 16x4 LCD.

Messages longer than the four-line LCD view can scroll automatically on the receiver.

## Repository layout

```text
433Mhz comm.html  HTML reference or documentation
firmware/         generated ELF, HEX, and object files
lib/RX/           receiver headers and configuration
lib/TX/           transmitter headers and configuration
src/RX/           receiver C sources
src/TX/           transmitter C sources
datasheet/        component documentation
makefile          AVR build and flash targets
platformio.ini    PlatformIO environment configuration
sys comm.pdsprj   Proteus project design file
```

## Cleaning

Remove generated transmitter and receiver build output:

```bash
make clean
```

Clean only one side:

```bash
make clean-tx
make clean-rx
```

## Notes

- Verify voltage and logic-level compatibility between the RF modules and ATmega32 board.
- Follow local radio-frequency regulations and use a suitable antenna and frequency range.
- The Proteus project, HTML file, and datasheets in the repository can provide additional circuit and component context.
