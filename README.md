# NES2USB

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

The bundled LUFA library remains governed by its own license; see the notes in the
LICENSE file.
