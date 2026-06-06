# Wiring

## SSD1289 TFT

| SSD1289 Signal | Tiva C Pin | Notes |
|---|---|---|
| D0-D7 | PB0-PB7 | Lower byte |
| D8-D11 | PC4-PC7 | Middle nibble |
| D12-D15 | PE0-PE3 | Upper nibble |
| RS / DC | PE4 | Command/data select |
| WR | PE5 | Write strobe |
| RD | PD2 | Held high in this write-only driver |
| CS | PA6 | LCD chip select |
| RESET | PA7 | LCD reset |
| VCC | 3.3 V | Use correct module voltage |
| GND | GND | Common ground |

## SD Card

| SD Signal | Tiva C Pin | Notes |
|---|---|---|
| SCK | PA2 / SSI0CLK | SPI clock |
| CS | PA3 | Manual GPIO chip select |
| MISO | PA4 / SSI0RX | Card to MCU |
| MOSI | PA5 / SSI0TX | MCU to card |
| VCC | 3.3 V | Do not use 5 V signaling |
| GND | GND | Common ground |

## Electrical Notes

The TM4C123 uses 3.3 V logic. Make sure the display module and SD-card adapter are compatible with 3.3 V logic, or use level shifting.

The 16-bit LCD bus uses many GPIO pins. If you change any wiring, update `include/board.h` and `src/board_tm4c123.c` together.
