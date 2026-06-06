# ARM GCC Build Instructions

This project is built with `arm-none-eabi-gcc` and TI TivaWare DriverLib.

## Requirements

Install:

- `arm-none-eabi-gcc`
- `make`
- TI TivaWare C Series
- optional: `lm4flash`

On Ubuntu-like systems:

```bash
sudo apt update
sudo apt install gcc-arm-none-eabi make
```

Install TivaWare from TI and note the installation path. The Makefile defaults to:

```text
$(HOME)/ti/TivaWare_C_Series-2.2.0.295
```

Override the path if your TivaWare install is somewhere else:

```bash
make TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295
```

## Build

```bash
make TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295
```

Outputs:

```text
build/tiva-ssd1289-sd-demo.elf
build/tiva-ssd1289-sd-demo.bin
build/tiva-ssd1289-sd-demo.hex
build/tiva-ssd1289-sd-demo.map
```

## Inspect Build Configuration

```bash
make print-config TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295
```

## Flash

With `lm4flash`:

```bash
make flash TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295
```

## Clean

```bash
make clean
```

## Build System Notes

The project includes:

- `src/startup_gcc.c` for the Cortex-M vector table and reset handler
- `tm4c123gh6pm.ld` for flash/RAM placement
- `Makefile` for ARM GCC builds

No IDE project files are required.
