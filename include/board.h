#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include <stdbool.h>

#define LCD_WIDTH   240u
#define LCD_HEIGHT  320u

/*
 * Target: TI Tiva C / TM4C123GH6PM LaunchPad-style wiring.
 *
 * SSD1289 16-bit data bus:
 *   D0..D7    -> PB0..PB7
 *   D8..D11   -> PC4..PC7
 *   D12..D15  -> PE0..PE3
 *
 * SSD1289 control:
 *   RS / DC   -> PE4
 *   WR        -> PE5
 *   RD        -> PD2
 *   CS        -> PA6
 *   RESET     -> PA7
 *
 * SD card SPI, SSI0:
 *   SCK       -> PA2 / SSI0CLK
 *   CS        -> PA3 / GPIO output
 *   MISO      -> PA4 / SSI0RX
 *   MOSI      -> PA5 / SSI0TX
 */

#define SD_SPI_SLOW_HZ  400000u
#define SD_SPI_FAST_HZ  10000000u

void board_init(void);
void board_delay_cycles(uint32_t cycles);
void board_delay_ms(uint32_t ms);
uint32_t board_clock_hz(void);

void board_sd_spi_set_speed(uint32_t hz);
uint8_t board_sd_spi_transfer(uint8_t value);
void board_sd_cs_assert(void);
void board_sd_cs_deassert(void);

void board_lcd_cs_assert(void);
void board_lcd_cs_deassert(void);
void board_lcd_reset_assert(void);
void board_lcd_reset_deassert(void);
void board_lcd_write_command_bus(uint8_t command);
void board_lcd_write_data_bus(uint16_t data);

void board_uart_puts(const char *text);

#endif
