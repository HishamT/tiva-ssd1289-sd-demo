#include "sd_spi.h"

#include <stdint.h>
#include <stdbool.h>

#include "board.h"

#define CMD0    0u
#define CMD8    8u
#define CMD12   12u
#define CMD16   16u
#define CMD17   17u
#define CMD55   55u
#define CMD58   58u
#define ACMD41  41u

#define R1_IDLE_STATE       0x01u
#define R1_ILLEGAL_COMMAND  0x04u
#define DATA_START_TOKEN    0xFEu

#define SD_COMMAND_RETRIES      16u
#define SD_READY_RETRIES        50000u
#define SD_TOKEN_RETRIES        50000u
#define SD_INIT_RETRIES         2000u

static uint8_t spi_transfer(uint8_t value) {
  return board_sd_spi_transfer(value);
}

static void clock_dummy_bytes(uint16_t count) {
  while (count--) {
    spi_transfer(0xFFu);
  }
}

static bool wait_ready(uint32_t attempts) {
  while (attempts--) {
    if (spi_transfer(0xFFu) == 0xFFu) {
      return true;
    }
  }

  return false;
}

static void select_card(void) {
  board_sd_cs_assert();
  spi_transfer(0xFFu);
}

static void deselect_card(void) {
  board_sd_cs_deassert();
  spi_transfer(0xFFu);
}

static uint8_t command_crc(uint8_t cmd) {
  if (cmd == CMD0) {
    return 0x95u;
  }

  if (cmd == CMD8) {
    return 0x87u;
  }

  return 0xFFu;
}

static sd_status_t send_command_raw(uint8_t cmd,
                                    uint32_t arg,
                                    uint8_t *r1) {
  uint8_t response = 0xFFu;

  if (cmd != CMD12 && !wait_ready(SD_READY_RETRIES)) {
    return SD_STATUS_TIMEOUT;
  }

  spi_transfer((uint8_t)(0x40u | cmd));
  spi_transfer((uint8_t)(arg >> 24));
  spi_transfer((uint8_t)(arg >> 16));
  spi_transfer((uint8_t)(arg >> 8));
  spi_transfer((uint8_t)arg);
  spi_transfer(command_crc(cmd));

  if (cmd == CMD12) {
    spi_transfer(0xFFu);
  }

  for (uint8_t i = 0; i < SD_COMMAND_RETRIES; i++) {
    response = spi_transfer(0xFFu);
    if ((response & 0x80u) == 0u) {
      *r1 = response;
      return SD_STATUS_OK;
    }
  }

  *r1 = response;
  return SD_STATUS_TIMEOUT;
}

static sd_status_t send_command(uint8_t cmd,
                                uint32_t arg,
                                uint8_t *r1) {
  sd_status_t status;

  select_card();
  status = send_command_raw(cmd, arg, r1);
  deselect_card();

  return status;
}

static sd_status_t send_app_command(uint8_t acmd,
                                    uint32_t arg,
                                    uint8_t *r1) {
  sd_status_t status = send_command(CMD55, 0u, r1);

  if (status != SD_STATUS_OK) {
    return status;
  }

  if (*r1 > R1_IDLE_STATE) {
    return SD_STATUS_BAD_RESPONSE;
  }

  return send_command(acmd, arg, r1);
}

static sd_status_t read_ocr(uint32_t *ocr, uint8_t *r1) {
  sd_status_t status;
  uint8_t response;

  select_card();
  status = send_command_raw(CMD58, 0u, &response);
  if (status != SD_STATUS_OK) {
    deselect_card();
    return status;
  }

  *ocr = ((uint32_t)spi_transfer(0xFFu) << 24);
  *ocr |= ((uint32_t)spi_transfer(0xFFu) << 16);
  *ocr |= ((uint32_t)spi_transfer(0xFFu) << 8);
  *ocr |= spi_transfer(0xFFu);
  deselect_card();

  *r1 = response;
  return SD_STATUS_OK;
}

sd_status_t sd_init(sd_card_t *card) {
  uint8_t r1 = 0xFFu;
  uint32_t ocr = 0u;
  sd_status_t status;

  if (card == 0) {
    return SD_STATUS_IO_ERROR;
  }

  card->initialized = false;
  card->high_capacity = false;
  card->ocr = 0u;

  board_sd_spi_set_speed(SD_SPI_SLOW_HZ);
  board_sd_cs_deassert();
  clock_dummy_bytes(10u);

  for (uint16_t i = 0; i < 100u; i++) {
    status = send_command(CMD0, 0u, &r1);
    if (status == SD_STATUS_OK && r1 == R1_IDLE_STATE) {
      break;
    }
  }

  if (r1 != R1_IDLE_STATE) {
    return SD_STATUS_BAD_RESPONSE;
  }

  select_card();
  status = send_command_raw(CMD8, 0x000001AAu, &r1);
  uint8_t r7_0 = spi_transfer(0xFFu);
  uint8_t r7_1 = spi_transfer(0xFFu);
  uint8_t r7_2 = spi_transfer(0xFFu);
  uint8_t r7_3 = spi_transfer(0xFFu);
  (void)r7_0;
  (void)r7_1;
  deselect_card();

  if (status != SD_STATUS_OK) {
    return status;
  }

  if ((r1 & R1_ILLEGAL_COMMAND) != 0u) {
    return SD_STATUS_UNSUPPORTED;
  }

  if (r7_2 != 0x01u || r7_3 != 0xAAu) {
    return SD_STATUS_BAD_RESPONSE;
  }

  for (uint16_t i = 0; i < SD_INIT_RETRIES; i++) {
    status = send_app_command(ACMD41, 0x40000000u, &r1);
    if (status == SD_STATUS_OK && r1 == 0x00u) {
      break;
    }
    board_delay_ms(1u);
  }

  if (r1 != 0x00u) {
    return SD_STATUS_TIMEOUT;
  }

  status = read_ocr(&ocr, &r1);
  if (status != SD_STATUS_OK) {
    return status;
  }

  if (r1 != 0x00u) {
    return SD_STATUS_BAD_RESPONSE;
  }

  card->ocr = ocr;
  card->high_capacity = ((ocr & 0x40000000u) != 0u);

  if (!card->high_capacity) {
    status = send_command(CMD16, SD_BLOCK_SIZE, &r1);
    if (status != SD_STATUS_OK || r1 != 0x00u) {
      return SD_STATUS_BAD_RESPONSE;
    }
  }

  card->initialized = true;
  board_sd_spi_set_speed(SD_SPI_FAST_HZ);

  return SD_STATUS_OK;
}

static uint32_t command_address(const sd_card_t *card, uint32_t lba) {
  return card->high_capacity ? lba : (lba * SD_BLOCK_SIZE);
}

sd_status_t sd_read_sector_stream(const sd_card_t *card,
                                  uint32_t lba,
                                  sd_byte_callback_t callback,
                                  void *context) {
  uint8_t r1;
  sd_status_t status;
  uint8_t token = 0xFFu;

  if (card == 0 || !card->initialized || callback == 0) {
    return SD_STATUS_IO_ERROR;
  }

  select_card();
  status = send_command_raw(CMD17, command_address(card, lba), &r1);
  if (status != SD_STATUS_OK) {
    deselect_card();
    return status;
  }

  if (r1 != 0x00u) {
    deselect_card();
    return SD_STATUS_BAD_RESPONSE;
  }

  for (uint32_t i = 0; i < SD_TOKEN_RETRIES; i++) {
    token = spi_transfer(0xFFu);
    if (token == DATA_START_TOKEN) {
      break;
    }
  }

  if (token != DATA_START_TOKEN) {
    deselect_card();
    return SD_STATUS_TIMEOUT;
  }

  for (uint16_t i = 0; i < SD_BLOCK_SIZE; i++) {
    if (!callback(spi_transfer(0xFFu), context)) {
      /* Finish the block transaction even if the consumer stops early. */
      for (uint16_t j = (uint16_t)(i + 1u); j < SD_BLOCK_SIZE; j++) {
        (void)spi_transfer(0xFFu);
      }
      break;
    }
  }

  (void)spi_transfer(0xFFu);
  (void)spi_transfer(0xFFu);
  deselect_card();

  return SD_STATUS_OK;
}

sd_status_t sd_read_sectors_stream(const sd_card_t *card,
                                   uint32_t start_lba,
                                   uint32_t count,
                                   sd_byte_callback_t callback,
                                   void *context) {
  for (uint32_t i = 0; i < count; i++) {
    sd_status_t status = sd_read_sector_stream(card, start_lba + i, callback, context);
    if (status != SD_STATUS_OK) {
      return status;
    }
  }

  return SD_STATUS_OK;
}

const char *sd_status_string(sd_status_t status) {
  switch (status) {
    case SD_STATUS_OK:
      return "OK";
    case SD_STATUS_TIMEOUT:
      return "timeout";
    case SD_STATUS_BAD_RESPONSE:
      return "bad response";
    case SD_STATUS_UNSUPPORTED:
      return "unsupported card";
    case SD_STATUS_IO_ERROR:
      return "I/O error";
    default:
      return "unknown";
  }
}
