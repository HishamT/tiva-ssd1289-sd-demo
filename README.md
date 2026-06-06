# Tiva C SSD1289 TFT + SD Card Demo

A bare-metal embedded C project for the TI Tiva C / TM4C123GH6PM that drives an SSD1289-based 240x320 TFT LCD over a 16-bit parallel bus and streams raw RGB565 image data from an SD card over SPI.

> Status: educational hardware project. The code is organized for ARM GCC and TivaWare DriverLib. It should be validated on the exact TFT module, SD module, and wiring used on the bench.

## What It Demonstrates

- ARM Cortex-M bare-metal firmware structure
- ARM GCC build system using `arm-none-eabi-gcc`
- TM4C123 peripheral setup with TivaWare DriverLib
- GPIO-driven 16-bit parallel TFT bus
- SSD1289 register initialization
- RGB565 pixel writes
- Full-screen fills and test patterns
- SPI-based SD card initialization
- SDHC vs SDSC block addressing
- Timeout-based SD command handling
- Streaming SD data to the LCD without a full-frame buffer
- Clean separation between board support, display driver, SD transport, image streaming, and application code

## Hardware Target

The default pin mapping targets a TM4C123GH6PM LaunchPad-style setup.

### SSD1289 TFT wiring

| SSD1289 Signal | Tiva C Pin |
|---|---|
| D0-D7 | PB0-PB7 |
| D8-D11 | PC4-PC7 |
| D12-D15 | PE0-PE3 |
| RS / DC | PE4 |
| WR | PE5 |
| RD | PD2 |
| CS | PA6 |
| RESET | PA7 |

### SD card wiring

| SD Signal | Tiva C Pin |
|---|---|
| SCK | PA2 / SSI0CLK |
| CS | PA3 / GPIO output |
| MISO | PA4 / SSI0RX |
| MOSI | PA5 / SSI0TX |

Use 3.3 V signaling. Do not connect a 5 V SD module or TFT interface directly to the TM4C pins unless the module provides proper level shifting.

## Repository Layout

```text
.
├── Makefile
├── README.md
├── include/
│   ├── board.h
│   ├── image_stream.h
│   ├── sd_spi.h
│   └── ssd1289.h
├── src/
│   ├── board_tm4c123.c
│   ├── image_stream.c
│   ├── main.c
│   ├── sd_spi.c
│   ├── ssd1289.c
│   └── startup_gcc.c
├── docs/
│   ├── architecture.md
│   ├── build.md
│   ├── image-format.md
│   ├── limitations.md
│   ├── roadmap.md
│   └── wiring.md
└── tm4c123gh6pm.ld
```

## Build Requirements

- `arm-none-eabi-gcc`
- `make`
- TI TivaWare C Series
- Optional: `lm4flash` for flashing from Linux

On Ubuntu-like systems:

```bash
sudo apt update
sudo apt install gcc-arm-none-eabi make
```

Install TivaWare from TI and note the installation path. The Makefile defaults to:

```text
$(HOME)/ti/TivaWare_C_Series-2.2.0.295
```

Override it if needed:

```bash
make TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295
```

The build produces:

```text
build/tiva-ssd1289-sd-demo.elf
build/tiva-ssd1289-sd-demo.bin
build/tiva-ssd1289-sd-demo.hex
build/tiva-ssd1289-sd-demo.map
```

Flash with `lm4flash`:

```bash
make flash TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295
```

## Demo Behavior

On startup, the firmware:

1. Initializes the TM4C clock, GPIO, UART, SSI0, LCD bus, and SD chip-select.
2. Initializes the SSD1289 display.
3. Attempts to initialize the SD card.
4. If SD initialization succeeds, streams a raw 240x320 RGB565 image from LBA 0 to the display.
5. If SD initialization fails, shows a simple color-bar test pattern.

## Image Data Format

The default demo expects raw RGB565 little-endian image data starting at SD card LBA 0.

For a 240x320 display:

```text
240 * 320 * 2 = 153,600 bytes = 300 sectors
```

This is not a FAT filesystem demo. It reads raw sectors directly. See `docs/image-format.md` for details.

## Design Summary

The project separates responsibilities into small modules:

- `board_tm4c123.c` owns pin mapping and MCU peripherals.
- `ssd1289.c` owns the display controller protocol.
- `sd_spi.c` owns SD-card SPI initialization and sector reads.
- `image_stream.c` converts incoming bytes into RGB565 pixels.
- `main.c` is a small demo application.

## Current Limitations

- The SSD1289 initialization sequence may need tuning for your exact TFT panel.
- The SD path reads raw sectors, not files from FAT32.
- The code assumes the image is already converted to raw RGB565.
- The project has not been hardware-tested in this environment.
- TivaWare must be installed locally to build.

## License

MIT License. See `LICENSE`.
