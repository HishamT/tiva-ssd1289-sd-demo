#ifndef IMAGE_STREAM_H
#define IMAGE_STREAM_H

#include <stdint.h>
#include <stdbool.h>

#include "ssd1289.h"
#include "sd_spi.h"

typedef enum {
  IMAGE_FORMAT_RGB565_LE = 0,
  IMAGE_FORMAT_RGB565_BE
} image_format_t;

typedef struct {
  uint32_t pixels_remaining;
  uint8_t pending_byte;
  bool has_pending_byte;
  image_format_t format;
} image_stream_t;

void image_stream_init(image_stream_t *stream,
                       uint16_t width,
                       uint16_t height,
                       image_format_t format);
bool image_stream_rgb565_callback(uint8_t byte, void *context);

#endif
