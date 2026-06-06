# Contributing

This is a small educational embedded systems project. Contributions should keep the code readable and hardware-focused.

## Guidelines

- Keep board-specific code in `board_tm4c123.c`.
- Keep SSD1289 protocol code in `ssd1289.c`.
- Keep SD-card protocol code in `sd_spi.c`.
- Avoid large RAM buffers unless the memory tradeoff is documented.
- Prefer timeout-based hardware waits over infinite loops.
- Document any pinout changes in `docs/wiring.md`.
