# Limitations

This is an educational driver/demo project, not a production graphics stack.

## Display Limitations

- The SSD1289 initialization table may need tuning for different TFT modules.
- The driver is write-only and keeps RD high.
- There is no framebuffer.
- Drawing primitives are intentionally minimal.
- There is no text rendering layer yet.

## SD Limitations

- The demo reads raw sectors, not files from a filesystem.
- FAT16/FAT32 lookup is not implemented in this version.
- Only CMD17 single-sector reads are exposed publicly.
- Multi-sector reads are implemented as repeated single-sector reads for simplicity.
- The SD card must support SPI mode.

## Build Limitations

- Requires TivaWare DriverLib.
- The Makefile targets TM4C123GH6PM by default.
- The code has not been hardware-tested in this environment.

## Safety Notes

The `dd` command in the image-format notes can overwrite storage devices. Double-check the target device before writing raw image data to an SD card.
