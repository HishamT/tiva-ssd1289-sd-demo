#include "ssd1289.h"

#include <stdint.h>
#include <stdbool.h>

#include "board.h"

#define SSD1289_REG_OSC_START        0x00u
#define SSD1289_REG_DRIVER_OUTPUT    0x01u
#define SSD1289_REG_LCD_DRIVE_AC     0x02u
#define SSD1289_REG_ENTRY_MODE       0x11u
#define SSD1289_REG_DISPLAY_CONTROL  0x07u
#define SSD1289_REG_H_RAM_START_END  0x44u
#define SSD1289_REG_V_RAM_START      0x45u
#define SSD1289_REG_V_RAM_END        0x46u
#define SSD1289_REG_RAM_X            0x4Eu
#define SSD1289_REG_RAM_Y            0x4Fu
#define SSD1289_REG_RAM_DATA         0x22u

static uint16_t clamp_u16(uint16_t value, uint16_t max_value) {
  return (value > max_value) ? max_value : value;
}

static void write_command(uint8_t command) {
  board_lcd_write_command_bus(command);
}

static void write_data(uint16_t data) {
  board_lcd_write_data_bus(data);
}

void ssd1289_write_register(uint8_t reg, uint16_t value) {
  write_command(reg);
  write_data(value);
}

void ssd1289_init(void) {
  board_lcd_reset_deassert();
  board_delay_ms(10);
  board_lcd_reset_assert();
  board_delay_ms(30);
  board_lcd_reset_deassert();
  board_delay_ms(120);

  board_lcd_cs_assert();

  ssd1289_write_register(0x00, 0x0001);
  ssd1289_write_register(0x03, 0xA8A4);
  ssd1289_write_register(0x0C, 0x0000);
  ssd1289_write_register(0x0D, 0x080C);
  ssd1289_write_register(0x0E, 0x2B00);
  ssd1289_write_register(0x1E, 0x00B7);
  ssd1289_write_register(SSD1289_REG_DRIVER_OUTPUT, 0x2B3F);
  ssd1289_write_register(SSD1289_REG_LCD_DRIVE_AC, 0x0600);
  ssd1289_write_register(0x10, 0x0000);
  ssd1289_write_register(SSD1289_REG_ENTRY_MODE, 0x6070);
  ssd1289_write_register(0x05, 0x0000);
  ssd1289_write_register(0x06, 0x0000);
  ssd1289_write_register(0x16, 0xEF1C);
  ssd1289_write_register(0x17, 0x0003);
  ssd1289_write_register(SSD1289_REG_DISPLAY_CONTROL, 0x0233);
  ssd1289_write_register(0x0B, 0x0000);
  ssd1289_write_register(0x0F, 0x0000);
  ssd1289_write_register(0x41, 0x0000);
  ssd1289_write_register(0x42, 0x0000);
  ssd1289_write_register(0x48, 0x0000);
  ssd1289_write_register(0x49, 0x013F);
  ssd1289_write_register(0x4A, 0x0000);
  ssd1289_write_register(0x4B, 0x0000);
  ssd1289_write_register(SSD1289_REG_H_RAM_START_END, 0xEF00);
  ssd1289_write_register(SSD1289_REG_V_RAM_START, 0x0000);
  ssd1289_write_register(SSD1289_REG_V_RAM_END, 0x013F);
  ssd1289_write_register(0x30, 0x0707);
  ssd1289_write_register(0x31, 0x0204);
  ssd1289_write_register(0x32, 0x0204);
  ssd1289_write_register(0x33, 0x0502);
  ssd1289_write_register(0x34, 0x0507);
  ssd1289_write_register(0x35, 0x0204);
  ssd1289_write_register(0x36, 0x0204);
  ssd1289_write_register(0x37, 0x0502);
  ssd1289_write_register(0x3A, 0x0302);
  ssd1289_write_register(0x3B, 0x0302);
  ssd1289_write_register(0x23, 0x0000);
  ssd1289_write_register(0x24, 0x0000);
  ssd1289_write_register(0x25, 0x8000);
  ssd1289_write_register(SSD1289_REG_RAM_X, 0x0000);
  ssd1289_write_register(SSD1289_REG_RAM_Y, 0x0000);

  board_lcd_cs_deassert();

  ssd1289_fill_screen(SSD1289_COLOR_BLACK);
}

void ssd1289_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1) {
  x0 = clamp_u16(x0, LCD_WIDTH - 1u);
  x1 = clamp_u16(x1, LCD_WIDTH - 1u);
  y0 = clamp_u16(y0, LCD_HEIGHT - 1u);
  y1 = clamp_u16(y1, LCD_HEIGHT - 1u);

  if (x1 < x0) {
    uint16_t tmp = x0;
    x0 = x1;
    x1 = tmp;
  }

  if (y1 < y0) {
    uint16_t tmp = y0;
    y0 = y1;
    y1 = tmp;
  }

  board_lcd_cs_assert();
  ssd1289_write_register(SSD1289_REG_H_RAM_START_END, (uint16_t)((x1 << 8) | x0));
  ssd1289_write_register(SSD1289_REG_V_RAM_START, y0);
  ssd1289_write_register(SSD1289_REG_V_RAM_END, y1);
  ssd1289_write_register(SSD1289_REG_RAM_X, x0);
  ssd1289_write_register(SSD1289_REG_RAM_Y, y0);
  board_lcd_cs_deassert();
}

void ssd1289_start_memory_write(void) {
  board_lcd_cs_assert();
  write_command(SSD1289_REG_RAM_DATA);
}

void ssd1289_write_pixel(uint16_t color) {
  write_data(color);
}

void ssd1289_fill_screen(uint16_t color) {
  ssd1289_fill_rect(0, 0, LCD_WIDTH, LCD_HEIGHT, color);
}

void ssd1289_draw_pixel(uint16_t x, uint16_t y, uint16_t color) {
  if (x >= LCD_WIDTH || y >= LCD_HEIGHT) {
    return;
  }

  ssd1289_set_window(x, y, x, y);
  ssd1289_start_memory_write();
  ssd1289_write_pixel(color);
  board_lcd_cs_deassert();
}

void ssd1289_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
  uint32_t pixels;

  if (x >= LCD_WIDTH || y >= LCD_HEIGHT || w == 0u || h == 0u) {
    return;
  }

  if ((uint32_t)x + w > LCD_WIDTH) {
    w = LCD_WIDTH - x;
  }

  if ((uint32_t)y + h > LCD_HEIGHT) {
    h = LCD_HEIGHT - y;
  }

  pixels = (uint32_t)w * h;

  ssd1289_set_window(x, y, (uint16_t)(x + w - 1u), (uint16_t)(y + h - 1u));
  ssd1289_start_memory_write();

  while (pixels--) {
    ssd1289_write_pixel(color);
  }

  board_lcd_cs_deassert();
}

void ssd1289_test_pattern(void) {
  ssd1289_fill_rect(0, 0, LCD_WIDTH, LCD_HEIGHT / 4u, SSD1289_COLOR_RED);
  ssd1289_fill_rect(0, LCD_HEIGHT / 4u, LCD_WIDTH, LCD_HEIGHT / 4u, SSD1289_COLOR_GREEN);
  ssd1289_fill_rect(0, LCD_HEIGHT / 2u, LCD_WIDTH, LCD_HEIGHT / 4u, SSD1289_COLOR_BLUE);
  ssd1289_fill_rect(0, (LCD_HEIGHT * 3u) / 4u, LCD_WIDTH, LCD_HEIGHT / 4u, SSD1289_COLOR_WHITE);
}
