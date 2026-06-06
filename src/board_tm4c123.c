#include "board.h"

#include <stdint.h>
#include <stdbool.h>

#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/pin_map.h"
#include "driverlib/ssi.h"
#include "driverlib/sysctl.h"
#include "driverlib/uart.h"

#define LCD_DATA_LOW_BASE   GPIO_PORTB_BASE
#define LCD_DATA_MID_BASE   GPIO_PORTC_BASE
#define LCD_DATA_HIGH_BASE  GPIO_PORTE_BASE

#define LCD_DATA_LOW_MASK   0xFFu
#define LCD_DATA_MID_MASK   0xF0u
#define LCD_DATA_HIGH_MASK  0x0Fu

#define LCD_RS_BASE         GPIO_PORTE_BASE
#define LCD_RS_PIN          GPIO_PIN_4
#define LCD_WR_BASE         GPIO_PORTE_BASE
#define LCD_WR_PIN          GPIO_PIN_5
#define LCD_RD_BASE         GPIO_PORTD_BASE
#define LCD_RD_PIN          GPIO_PIN_2
#define LCD_CS_BASE         GPIO_PORTA_BASE
#define LCD_CS_PIN          GPIO_PIN_6
#define LCD_RST_BASE        GPIO_PORTA_BASE
#define LCD_RST_PIN         GPIO_PIN_7

#define SD_CS_BASE          GPIO_PORTA_BASE
#define SD_CS_PIN           GPIO_PIN_3

#define UART0_BASE_ADDR     UART0_BASE

static uint32_t g_clock_hz;

static void wait_for_peripheral(uint32_t peripheral) {
  while (!SysCtlPeripheralReady(peripheral)) {
  }
}

static void drain_ssi0_rx_fifo(void) {
  uint32_t value;
  while (SSIDataGetNonBlocking(SSI0_BASE, &value)) {
  }
}

void board_init(void) {
  SysCtlClockSet(SYSCTL_SYSDIV_3 |
                 SYSCTL_USE_PLL |
                 SYSCTL_XTAL_16MHZ |
                 SYSCTL_OSC_MAIN);
  g_clock_hz = SysCtlClockGet();

  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_SSI0);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);

  wait_for_peripheral(SYSCTL_PERIPH_GPIOA);
  wait_for_peripheral(SYSCTL_PERIPH_GPIOB);
  wait_for_peripheral(SYSCTL_PERIPH_GPIOC);
  wait_for_peripheral(SYSCTL_PERIPH_GPIOD);
  wait_for_peripheral(SYSCTL_PERIPH_GPIOE);
  wait_for_peripheral(SYSCTL_PERIPH_SSI0);
  wait_for_peripheral(SYSCTL_PERIPH_UART0);

  GPIOPinConfigure(GPIO_PA0_U0RX);
  GPIOPinConfigure(GPIO_PA1_U0TX);
  GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);
  UARTConfigSetExpClk(UART0_BASE_ADDR,
                      g_clock_hz,
                      115200,
                      UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);
  UARTEnable(UART0_BASE_ADDR);

  GPIOPinTypeGPIOOutput(GPIO_PORTB_BASE, LCD_DATA_LOW_MASK);
  GPIOPinTypeGPIOOutput(GPIO_PORTC_BASE, LCD_DATA_MID_MASK);
  GPIOPinTypeGPIOOutput(GPIO_PORTE_BASE,
                        LCD_DATA_HIGH_MASK | LCD_RS_PIN | LCD_WR_PIN);
  GPIOPinTypeGPIOOutput(GPIO_PORTD_BASE, LCD_RD_PIN);
  GPIOPinTypeGPIOOutput(GPIO_PORTA_BASE, LCD_CS_PIN | LCD_RST_PIN | SD_CS_PIN);

  GPIOPadConfigSet(GPIO_PORTB_BASE, LCD_DATA_LOW_MASK, GPIO_STRENGTH_8MA, GPIO_PIN_TYPE_STD);
  GPIOPadConfigSet(GPIO_PORTC_BASE, LCD_DATA_MID_MASK, GPIO_STRENGTH_8MA, GPIO_PIN_TYPE_STD);
  GPIOPadConfigSet(GPIO_PORTE_BASE,
                   LCD_DATA_HIGH_MASK | LCD_RS_PIN | LCD_WR_PIN,
                   GPIO_STRENGTH_8MA,
                   GPIO_PIN_TYPE_STD);

  GPIOPinWrite(GPIO_PORTA_BASE, LCD_CS_PIN, LCD_CS_PIN);
  GPIOPinWrite(GPIO_PORTA_BASE, LCD_RST_PIN, LCD_RST_PIN);
  GPIOPinWrite(GPIO_PORTA_BASE, SD_CS_PIN, SD_CS_PIN);
  GPIOPinWrite(GPIO_PORTD_BASE, LCD_RD_PIN, LCD_RD_PIN);
  GPIOPinWrite(GPIO_PORTE_BASE, LCD_WR_PIN, LCD_WR_PIN);

  GPIOPinConfigure(GPIO_PA2_SSI0CLK);
  GPIOPinConfigure(GPIO_PA4_SSI0RX);
  GPIOPinConfigure(GPIO_PA5_SSI0TX);
  GPIOPinTypeSSI(GPIO_PORTA_BASE, GPIO_PIN_2 | GPIO_PIN_4 | GPIO_PIN_5);

  /* Use PA3 as a manual chip-select GPIO instead of SSI0FSS. */
  GPIOPinTypeGPIOOutput(GPIO_PORTA_BASE, SD_CS_PIN);
  board_sd_spi_set_speed(SD_SPI_SLOW_HZ);
}

void board_delay_cycles(uint32_t cycles) {
  if (cycles == 0u) {
    return;
  }
  SysCtlDelay(cycles);
}

void board_delay_ms(uint32_t ms) {
  uint32_t cycles_per_ms = g_clock_hz / 3000u;
  while (ms--) {
    SysCtlDelay(cycles_per_ms);
  }
}

uint32_t board_clock_hz(void) {
  return g_clock_hz;
}

void board_sd_spi_set_speed(uint32_t hz) {
  SSIDisable(SSI0_BASE);
  SSIConfigSetExpClk(SSI0_BASE,
                     g_clock_hz,
                     SSI_FRF_MOTO_MODE_0,
                     SSI_MODE_MASTER,
                     hz,
                     8);
  SSIEnable(SSI0_BASE);
  drain_ssi0_rx_fifo();
}

uint8_t board_sd_spi_transfer(uint8_t value) {
  uint32_t rx;

  SSIDataPut(SSI0_BASE, value);
  while (SSIBusy(SSI0_BASE)) {
  }
  SSIDataGet(SSI0_BASE, &rx);

  return (uint8_t)(rx & 0xFFu);
}

void board_sd_cs_assert(void) {
  GPIOPinWrite(SD_CS_BASE, SD_CS_PIN, 0u);
}

void board_sd_cs_deassert(void) {
  GPIOPinWrite(SD_CS_BASE, SD_CS_PIN, SD_CS_PIN);
}

void board_lcd_cs_assert(void) {
  GPIOPinWrite(LCD_CS_BASE, LCD_CS_PIN, 0u);
}

void board_lcd_cs_deassert(void) {
  GPIOPinWrite(LCD_CS_BASE, LCD_CS_PIN, LCD_CS_PIN);
}

void board_lcd_reset_assert(void) {
  GPIOPinWrite(LCD_RST_BASE, LCD_RST_PIN, 0u);
}

void board_lcd_reset_deassert(void) {
  GPIOPinWrite(LCD_RST_BASE, LCD_RST_PIN, LCD_RST_PIN);
}

static void lcd_wr_strobe(void) {
  GPIOPinWrite(LCD_WR_BASE, LCD_WR_PIN, 0u);
  GPIOPinWrite(LCD_WR_BASE, LCD_WR_PIN, LCD_WR_PIN);
}

void board_lcd_write_command_bus(uint8_t command) {
  GPIOPinWrite(LCD_RS_BASE, LCD_RS_PIN, 0u);
  GPIOPinWrite(LCD_DATA_LOW_BASE, LCD_DATA_LOW_MASK, command);
  lcd_wr_strobe();
}

void board_lcd_write_data_bus(uint16_t data) {
  uint8_t low = (uint8_t)(data & 0x00FFu);
  uint8_t mid = (uint8_t)((data >> 4) & 0x00F0u);
  uint8_t high = (uint8_t)((data >> 12) & 0x000Fu);

  GPIOPinWrite(LCD_RS_BASE, LCD_RS_PIN, LCD_RS_PIN);
  GPIOPinWrite(LCD_DATA_LOW_BASE, LCD_DATA_LOW_MASK, low);
  GPIOPinWrite(LCD_DATA_MID_BASE, LCD_DATA_MID_MASK, mid);
  GPIOPinWrite(LCD_DATA_HIGH_BASE, LCD_DATA_HIGH_MASK, high);
  lcd_wr_strobe();
}

void board_uart_puts(const char *text) {
  while (text && *text) {
    UARTCharPut(UART0_BASE_ADDR, *text++);
  }
}
