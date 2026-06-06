# Image Format

The demo streams raw RGB565 pixel data from the SD card directly to the SSD1289 display.

## Default Format

- Resolution: 240x320
- Pixel format: RGB565
- Endianness: little-endian by default
- Storage: raw sectors starting at LBA 0
- Filesystem: none

For a full-screen image:

```text
240 * 320 pixels * 2 bytes/pixel = 153,600 bytes
153,600 / 512 bytes/sector = 300 sectors
```

## Why Raw Sectors?

The original project streamed image data directly from the SD card into the TFT. This version preserves that idea to keep the demo simple and memory-efficient.

A future version could add FAT32 file lookup so the image could be loaded from a named file instead of fixed sectors.

## Converting an Image

One way to generate raw RGB565 little-endian output is to use Python with Pillow:

```python
from PIL import Image

img = Image.open("input.png").convert("RGB").resize((240, 320))

with open("image.rgb565", "wb") as f:
  for r, g, b in img.getdata():
    value = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
    f.write(bytes([value & 0xFF, value >> 8]))
```

Then write the raw file to the beginning of the SD card with care. This overwrites partition/filesystem data:

```bash
sudo dd if=image.rgb565 of=/dev/sdX bs=512 conv=fsync
```

Replace `/dev/sdX` with the correct device. Using the wrong device can destroy data.
