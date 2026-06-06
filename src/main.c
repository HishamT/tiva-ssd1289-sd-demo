#include <stdint.h>
#include <stdbool.h>

#include "board.h"
#include "ssd1289.h"
#include "sd_spi.h"
#include "image_stream.h"

#define IMAGE_START_LBA 0u
#define IMAGE_WIDTH     LCD_WIDTH
#define IMAGE_HEIGHT    LCD_HEIGHT
#define IMAGE_BYTES     ((uint32_t)IMAGE_WIDTH * IMAGE_HEIGHT * 2u)
#define IMAGE_SECTORS   ((IMAGE_BYTES + SD_BLOCK_SIZE - 1u) / SD_BLOCK_SIZE)

static void draw_sd_image_or_test_pattern(void) {
  sd_card_t card;
  sd_status_t status;
  image_stream_t stream;

  status = sd_init(&card);
  if (status != SD_STATUS_OK) {
    board_uart_puts("SD init failed: ");
    board_uart_puts(sd_status_string(status));
    board_uart_puts("\r\n");
    ssd1289_test_pattern();
    return;
  }

  board_uart_puts("SD init OK\r\n");

  ssd1289_set_window(0, 0, IMAGE_WIDTH - 1u, IMAGE_HEIGHT - 1u);
  ssd1289_start_memory_write();
  image_stream_init(&stream, IMAGE_WIDTH, IMAGE_HEIGHT, IMAGE_FORMAT_RGB565_LE);

  status = sd_read_sectors_stream(&card,
                                  IMAGE_START_LBA,
                                  IMAGE_SECTORS,
                                  image_stream_rgb565_callback,
                                  &stream);
  board_lcd_cs_deassert();

  if (status != SD_STATUS_OK) {
    board_uart_puts("SD image read failed: ");
    board_uart_puts(sd_status_string(status));
    board_uart_puts("\r\n");
  }
}

int main(void) {
  board_init();
  board_uart_puts("Tiva C SSD1289 SD demo\r\n");

  ssd1289_init();
  draw_sd_image_or_test_pattern();

  while (1) {
  }
}
