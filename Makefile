PROJECT := tiva-ssd1289-sd-demo
PART := TM4C123GH6PM
TARGET_ISA := TARGET_IS_TM4C123_RB1

TOOLCHAIN_PREFIX ?= arm-none-eabi
CC := $(TOOLCHAIN_PREFIX)-gcc
OBJCOPY := $(TOOLCHAIN_PREFIX)-objcopy
SIZE := $(TOOLCHAIN_PREFIX)-size

TIVAWARE_PATH ?= $(HOME)/ti/TivaWare_C_Series-2.2.0.295
DRIVERLIB := $(TIVAWARE_PATH)/driverlib/gcc/libdriver.a

BUILD_DIR := build
SRC_DIR := src
INC_DIR := include

SRCS := \
  $(SRC_DIR)/startup_gcc.c \
  $(SRC_DIR)/board_tm4c123.c \
  $(SRC_DIR)/ssd1289.c \
  $(SRC_DIR)/sd_spi.c \
  $(SRC_DIR)/image_stream.c \
  $(SRC_DIR)/main.c

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

CPU_FLAGS := \
  -mcpu=cortex-m4 \
  -mthumb

COMMON_FLAGS := \
  $(CPU_FLAGS) \
  -ffunction-sections \
  -fdata-sections \
  -DPART_$(PART) \
  -D$(TARGET_ISA) \
  -I$(INC_DIR) \
  -I$(TIVAWARE_PATH)

CFLAGS := \
  $(COMMON_FLAGS) \
  -std=c11 \
  -Wall \
  -Wextra \
  -Werror \
  -Os \
  -MMD \
  -MP

LDFLAGS := \
  $(CPU_FLAGS) \
  -T tm4c123gh6pm.ld \
  -Wl,--gc-sections \
  -Wl,-Map,$(BUILD_DIR)/$(PROJECT).map \
  -nostartfiles \
  -specs=nano.specs \
  -specs=nosys.specs

LDLIBS := \
  -Wl,--start-group \
  $(DRIVERLIB) \
  -lc \
  -lgcc \
  -Wl,--end-group

.PHONY: all clean flash size check-toolchain check-tivaware print-config

all: check-toolchain check-tivaware $(BUILD_DIR)/$(PROJECT).elf $(BUILD_DIR)/$(PROJECT).bin $(BUILD_DIR)/$(PROJECT).hex size

check-toolchain:
	@command -v $(CC) >/dev/null 2>&1 || { \
	  echo "Missing compiler: $(CC)"; \
	  echo "Install ARM GCC, for example: sudo apt install gcc-arm-none-eabi"; \
	  exit 1; \
	}

check-tivaware:
	@if [ ! -f "$(DRIVERLIB)" ]; then \
	  echo "Missing TivaWare DriverLib: $(DRIVERLIB)"; \
	  echo "Set TIVAWARE_PATH, for example:"; \
	  echo "  make TIVAWARE_PATH=/path/to/TivaWare_C_Series-2.2.0.295"; \
	  exit 1; \
	fi

print-config:
	@echo "PROJECT=$(PROJECT)"
	@echo "CC=$(CC)"
	@echo "TIVAWARE_PATH=$(TIVAWARE_PATH)"
	@echo "DRIVERLIB=$(DRIVERLIB)"

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(PROJECT).elf: $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) $(LDLIBS) -o $@

$(BUILD_DIR)/$(PROJECT).bin: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/$(PROJECT).hex: $(BUILD_DIR)/$(PROJECT).elf
	$(OBJCOPY) -O ihex $< $@

size: $(BUILD_DIR)/$(PROJECT).elf
	$(SIZE) $<

flash: $(BUILD_DIR)/$(PROJECT).bin
	lm4flash $<

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)
