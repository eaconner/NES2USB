# NES2USB

![NES2USB adapter](docs/img/nescontroller.png)

A USB adapter that lets you use classic NES, SNES, N64, and GameCube controllers on modern PCs.

The adapter converts the signals from standard retro controllers to USB input that your computer can recognize. It can be installed directly inside a controller housing, or you can build dedicated retro-port adapters for your desk setup.

## Compatibility

**Compatible controllers:** Original NES, SNES, N64, and GameCube controllers, plus third-party controllers like the RetroBit Max controller, Sega dogbone, Hori Advantage, and other standard controllers.

**Not compatible:** Specialized peripherals like the Zapper light gun, FourScore multi-tap adapters, etc.

## Hardware Requirements

### Microcontroller Programming

To program the ATmega8U2 microcontroller on the adapter board, you'll need to set the following fuse bits:

- **Low fuse:** 0xFF
- **High fuse:** 0xDF  
- **Extended fuse:** 0xFC

## Controller Selection

The adapter supports four controller protocols (NES, SNES, N64, GameCube), selected by two jumper pins on the PCB:

| JMP1 | JMP2 | Controller Protocol |
|------|------|-------------------|
| Open | Open | NES |
| Shorted | Open | SNES |
| Open | Shorted | N64 |
| Shorted | Shorted | GameCube |

The firmware reads these pins at startup to determine which protocol to use.

## Wiring

### NES Controller

| Pin | Wire Color |
|-----|------------|
| GND | Brown      |
| DATA| Yellow     |
| CLK | Red        |
| LATCH| Orange    |
| 3V3 | White      |

### SNES Controller

| Pin | Wire Color |
|-----|------------|
| GND | Brown      |
| DATA| Red        |
| CLK | Yellow     |
| LATCH| Orange    |
| 3V3 | White      |

### N64 Controller

| Pin | Wire Color |
|-----|------------|
| GND | Black      |
| DATA| White      |
| CLK | N/C        |
| LATCH| N/C       |
| 3V3 | Red        |

### GameCube Controller

**Note:** Yellow, White & Black wires are not used.

| Pin | Wire Color |
|-----|------------|
| GND | Green      |
| DATA| Red        |
| CLK | N/C        |
| LATCH| N/C       |
| 3V3 | Blue       |

## Building the Firmware

### Prerequisites

You'll need the following tools installed:

- **avr-gcc** — AVR GCC compiler (version 9.5.0 or later recommended)
- **avr-libc** — AVR C library
- **make** — build system
- **avrdude** (optional) — for flashing via command line
- **FLIP** (optional) — AtmelFLIP utility for flashing

**Note:** The LUFA library is included as a git submodule. After cloning the repository, initialize the submodule:

```bash
git submodule update --init --recursive
```

### Build Commands

Run `make` in the `firmware/` directory to build the firmware.

**Note:** The default `make` target runs `clean` at the end, which deletes the output files. To keep the build artifacts, use specific targets:

- `make hex` — build only the HEX file
- `make elf` — build only the ELF file
- `make bin` — build only the binary file

The output files are placed in the `firmware/bin/` directory.

## Flashing the Firmware

### Using avrdude

If you have avrdude installed, you can flash the firmware with:

```bash
make avrdude
```

Or manually with your preferred programmer:

```bash
avrdude -c <programmer> -p m8u2 -U flash:w:bin/atmega8u2-NES2USB.hex:i
```

### Using FLIP

If you have Atmel's FLIP installed, you can flash with:

```bash
make flip
```

### Using DFU

If your setup supports DFU (Device Firmware Upgrade), you can flash with:

```bash
make dfu
```

## Project Files

This repository includes:

- **Firmware:** Source code and compiled binaries for the microcontroller
- **Hardware:** Design files and documentation for the adapter

## License

This project is licensed under the [PolyForm Noncommercial License 1.0.0](LICENSE).
You are free to use, modify, and share it for personal, hobby, research, and other
noncommercial purposes. **Selling this project, pre-flashed units, or products or
services based on it is not permitted** without separate written permission from the
copyright holder. See the [LICENSE](LICENSE) file for full terms.

The LUFA library is included as a git submodule and remains governed by its own license.
