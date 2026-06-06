#include "image_stream.h"

#include <stdint.h>
#include <stdbool.h>

void image_stream_init(image_stream_t *stream,
                       uint16_t width,
                       uint16_t height,
                       image_format_t format) {
  stream->pixels_remaining = (uint32_t)width * height;
  stream->pending_byte = 0u;
  stream->has_pending_byte = false;
  stream->format = format;
}

bool image_stream_rgb565_callback(uint8_t byte, void *context) {
  image_stream_t *stream = (image_stream_t *)context;
  uint16_t pixel;

  if (stream->pixels_remaining == 0u) {
    return false;
  }

  if (!stream->has_pending_byte) {
    stream->pending_byte = byte;
    stream->has_pending_byte = true;
    return true;
  }

  if (stream->format == IMAGE_FORMAT_RGB565_LE) {
    pixel = (uint16_t)stream->pending_byte | ((uint16_t)byte << 8);
  } else {
    pixel = ((uint16_t)stream->pending_byte << 8) | byte;
  }

  ssd1289_write_pixel(pixel);
  stream->has_pending_byte = false;
  stream->pixels_remaining--;

  return stream->pixels_remaining != 0u;
}
