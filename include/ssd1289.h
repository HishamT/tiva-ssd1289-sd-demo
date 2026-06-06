#ifndef SSD1289_H
#define SSD1289_H

#include <stdint.h>
#include <stdbool.h>
#include "board.h"

#define SSD1289_COLOR_BLACK   0x0000u
#define SSD1289_COLOR_WHITE   0xFFFFu
#define SSD1289_COLOR_RED     0xF800u
#define SSD1289_COLOR_GREEN   0x07E0u
#define SSD1289_COLOR_BLUE    0x001Fu

void ssd1289_init(void);
void ssd1289_write_register(uint8_t reg, uint16_t value);
void ssd1289_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void ssd1289_start_memory_write(void);
void ssd1289_write_pixel(uint16_t color);
void ssd1289_fill_screen(uint16_t color);
void ssd1289_draw_pixel(uint16_t x, uint16_t y, uint16_t color);
void ssd1289_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ssd1289_test_pattern(void);

#endif
