#ifndef SD_SPI_H
#define SD_SPI_H

#include <stdint.h>
#include <stdbool.h>

#define SD_BLOCK_SIZE 512u

typedef enum {
  SD_STATUS_OK = 0,
  SD_STATUS_TIMEOUT,
  SD_STATUS_BAD_RESPONSE,
  SD_STATUS_UNSUPPORTED,
  SD_STATUS_IO_ERROR
} sd_status_t;

typedef struct {
  bool initialized;
  bool high_capacity;
  uint32_t ocr;
} sd_card_t;

typedef bool (*sd_byte_callback_t)(uint8_t byte, void *context);

sd_status_t sd_init(sd_card_t *card);
sd_status_t sd_read_sector_stream(const sd_card_t *card,
                                  uint32_t lba,
                                  sd_byte_callback_t callback,
                                  void *context);
sd_status_t sd_read_sectors_stream(const sd_card_t *card,
                                   uint32_t start_lba,
                                   uint32_t count,
                                   sd_byte_callback_t callback,
                                   void *context);
const char *sd_status_string(sd_status_t status);

#endif
