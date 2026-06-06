#include <stdint.h>
#include <stdbool.h>
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/interrupt.h"
#include "driverlib/timer.h"
#include "driverlib/pin_map.h"
#include "driverlib/ssi.h"
#include "inc/hw_ints.h"
#include "driverlib/cpu.h"
#include "driverlib/uart.h"
#include "lcdlibrary.h"
#include "SD.h"




//TI Stellaris LCD interface
//LCD 16-bit DATA [E3][E2][E1][E0][C7][C6][C5][C4][B7][B6][B5][B4][B3][B2][B1][B0]
//LCD control pins: 
//      RS(CD): E4
//      WR: E5
//      RD: D2
//      CS: A6
//      RST: A7
//
// SPI Pins:
//        CLK: A2
//        STE: A3 
//        MISO: A4 
//        MOSI: A5
//         
// Touch Screen, will be assigned later.




int main()
{


  
  SysCtlClockSet(SYSCTL_SYSDIV_3 | SYSCTL_USE_PLL | SYSCTL_XTAL_16MHZ | SYSCTL_OSC_MAIN);
  
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
  
 
  
  SysCtlPeripheralEnable(SYSCTL_PERIPH_SSI0);
  SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
  
  GPIOPinConfigure(GPIO_PA0_U0RX);
  GPIOPinConfigure(GPIO_PA1_U0TX);  
  GPIOPinTypeUART(0x40004000, 3);
  UARTConfigSetExpClk(0x4000C000, SysCtlClockGet(), 9600, (UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE));
  UARTEnable(0x4000C000);
  
  
  
  
 
  /******************** Initialize GPIO *************************************/
  GPIOPadConfigSet(GPIOA, 0xC0, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
  GPIOPinTypeGPIOOutput(GPIOA, 0xC0);
  GPIOPinWrite(GPIOA, 0xC0, LOW);
  
  GPIOPadConfigSet(GPIOB, 0xFF, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
  GPIOPinTypeGPIOOutput(GPIOB, 0xFF);
  GPIOPinWrite(GPIOB, 0xFF, LOW);
  
  GPIOPadConfigSet(GPIOC, 0xF0, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
  GPIOPinTypeGPIOOutput(GPIOC, 0xF0); 
  GPIOPinWrite(GPIOC, 0xF0, LOW);
  
  GPIOPadConfigSet(GPIOD, 0x4, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
  GPIOPinTypeGPIOOutput(GPIOD, 0x4); 
  GPIOPinWrite(GPIOD, 0x4, HIGH);
  
  GPIOPadConfigSet(GPIOE, 0x3F, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPU);
  GPIOPinTypeGPIOOutput(GPIOE, 0x3F);
  GPIOPinWrite(GPIOE, 0x3F, LOW);
   
  
  /**************************************************************************/
   
  
  /******************** Initialize SPI *************************************/
  GPIOPinConfigure(GPIO_PA2_SSI0CLK);
  GPIOPinConfigure(GPIO_PA4_SSI0RX);
  GPIOPinConfigure(GPIO_PA5_SSI0TX); 
  GPIOPinTypeSSI(0x40004000, 52);
  SSIDisable(SSIOne);
  SSIConfigSetExpClk(SSIOne, SysCtlClockGet(), SSI_FRF_MOTO_MODE_0, SSI_MODE_MASTER, 10000000, 8);
  SSIEnable(SSIOne);
  GPIOPadConfigSet(GPIOA, 8, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPD);
  GPIOPinTypeGPIOOutput(GPIOA, 8);
  /**************************************************************************/
  
  /******************** Initialize SD Card ***********************************/
  
    SDReset();
 
    SDCMD8();
 
    SDOCR();
 
    SDInit();
 
    SDOCR();
    
  /**************************************************************************/  
  
  SysCtlDelay(53333333);
  /******************** Initialize TFT Screen ********************************/
  initialize();
  /**************************************************************************/ 
  
  /******************** Draw Picture ********************************/
   draw();
  /**************************************************************************/ 
  
  
  while(1);
  
  return 0;
}
