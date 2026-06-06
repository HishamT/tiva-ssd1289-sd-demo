# Architecture

The project is split into four layers.

## 1. Board Support

Files:

- `include/board.h`
- `src/board_tm4c123.c`

This layer owns the TM4C123-specific details:

- system clock setup
- GPIO direction setup
- SSD1289 parallel bus pin writes
- SSI0 setup for SD-card SPI
- UART debug output
- chip-select handling

Keeping this code isolated makes it easier to change pin mappings later.

## 2. SSD1289 Display Driver

Files:

- `include/ssd1289.h`
- `src/ssd1289.c`

This layer owns SSD1289-specific behavior:

- reset sequence
- register initialization
- drawing window setup
- memory-write command
- pixel writes
- rectangle fills
- test pattern

The driver writes pixels directly over a 16-bit parallel bus. It does not allocate a framebuffer.

## 3. SD Card SPI Layer

Files:

- `include/sd_spi.h`
- `src/sd_spi.c`

This layer owns SD-card protocol details:

- slow SPI startup clock
- CMD0 reset
- CMD8 voltage/check-pattern command
- CMD55 + ACMD41 initialization
- CMD58 OCR read
- SDHC/SDSC addressing detection
- CMD17 single-sector reads
- timeout-based waits

The SD layer exposes streaming sector reads so data can be consumed byte-by-byte instead of stored in RAM.

## 4. Image Stream Layer

Files:

- `include/image_stream.h`
- `src/image_stream.c`

This layer converts incoming SD bytes into RGB565 pixels. The default format is little-endian RGB565 because that matches the original project behavior.

## Demo Application

File:

- `src/main.c`

The demo initializes the board and LCD, then tries to stream raw image data from SD card sector 0 to the display. If SD initialization fails, it falls back to a color-bar test pattern.
