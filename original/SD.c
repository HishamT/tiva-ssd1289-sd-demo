#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "driverlib/ssi.h"
#include "driverlib/pin_map.h"
#include "lcdlibrary.h"
#include "driverlib/interrupt.h"
#include "inc/hw_ints.h"
#include "driverlib/cpu.h"
#include "driverlib/uart.h"
#include "SD.h"

uint32_t SPIChar;
uint16_t temp;
uint16_t tftData;



void SDDelay(uint16_t cyc){
  
 
   for(int x = 0; x < cyc; x++){
     
       SSIDataPut(SSIOne, 255); // MOSI must remain high (idling) was clock is cycling for SD command processing.
       while(SPIBusy&BIT4); // Hold while communication is still active.
       SPIChar = *((volatile int*) 0x40008008);
       
      }
    
}


/*void CMDt (uint8_t CI, uint32_t arg, uint8_t crc7){
  
  uint8_t* a;
  
  CI |= TRANS;
  crc7 = crc7 << 1;
  crc7 |= 1;
  
  uint8_t cmd[6];
  
  cmd[0] = CI;
  
  a =(uint8_t*) &arg;
  
  for(int c = 4; c > 0; c--){
    
    cmd[c] = *a;
    a++;
    
  }
  
  cmd[5] = crc7;
  
  
  for (int c = 0; c < 6 ; c++){
    
    while (!(IFG2&UCA0TXIFG));                  
    UCA0TXBUF = UCB0TXBUF = cmd[c];   
    while((UCA0STAT&BIT0) && (UCB0STAT&BIT0));
    __delay_cycles(100000);
    
  }
  
       
  
   
}
*/

//*************************************************************************************
//
// SD card is operated by sending 48-bit command tokens via SPI. The first
// 8 bits are a 6-bit command index prefixed with the start transmission sequence 
// of 0 1. 
// The following 32 bits are the command argument. 
// The final 8 bits are a 7-bit CRC postfixed with a stop transmission bit (LSB = 1). 
// 
// CMD: Command Function. This function is the command that will be sent to the 
// SD card.
//
// CI: 6 bit command index (will be ORed with 0x40 for the complete 8 bit index 
// that includes the start transmission sequence).
//
// arg: Command Argument. 
//
// crc7: 7-bit CRC. This is only required for a few commands; otherwise pass 0xFF.
// Will be properly adjusted to include the stop transmission procedure.
//
// Refer to SD Specification for a list of commands and appropriate arguments.
//
//*************************************************************************************

void CMD (uint8_t CI, uint32_t arg, uint8_t crc7){
  
  uint8_t* a;
  
  CI |= TRANS;
  crc7 = crc7 << 1;
  crc7 |= 1;
  
  uint8_t cmd[6];
  
  cmd[0] = CI;
  
  a =(uint8_t*) &arg;
  
  for(int c = 4; c > 0; c--){
    
    cmd[c] = *a;
    a++;
    
  }
  
  cmd[5] = crc7;
   
  
  for(int c = 0; c < 6; c++){
      
      SSIDataPut(SSIOne, cmd[c]);
      while(SPIBusy&BIT4); // Hold while communication is still active.
      SPIChar = *((volatile int*) 0x40008008);
           
    }
   
}

//*************************************************************************************
//
// SD Reset Sequence.
// Chip Select (Pin 1.4) is initially high for 80 clock cycles. SD is selected by 
// asserting the Chip Select pin low and presenting CMD0. If succesful, SD card should  
// respond with R1 = 1.
//
//*************************************************************************************

void SDReset(void){
  
      
    GPIOPinWrite(GPIOA,8,8); // Chip Select (CS) is high (card not selected).
     
    
    // SD Card initialization sequence. 80 Clock cycles while CS is still high.
      for(int x = 0; x < 10; x++){
      SSIDataPut(SSIOne, 255);
      while(SPIBusy&BIT4); // Hold while communication is still active.
      SPIChar = *((volatile int*) 0x40008008);
       
       
    }
    
    //SSIDisable(SSIOne);
    GPIOPinConfigure(GPIO_PA3_SSI0FSS);
    GPIOPinTypeSSI(0x40004000, 60);
    //SSIEnable(SSIOne);
    
    // Send CMD0.
    
   //GPIOPinWrite(GPIOA,8,0); 
   CMD(0,0,0x4A);
   SDDelay(1);
   
   
    
            
     
     SSIDataPut(SSIOne, 255); //MOSI Idling
     while(SPIBusy&BIT4); // Hold while communication is still active.
     
     
     SPIChar = *((volatile int*) 0x40008008);
     
      
      
      
           
    SDDelay(1);
    
}

//*************************************************************************************
//
// SD Send Interface Condition (CMD 8).
// This command reveals the interface condition of the card. 
// The proper operating voltage is encoded in the response to this command.
// 
//*************************************************************************************
 
void SDCMD8 (void){

  
  
  CMD(0x8,0x00000136,0x77);
   
  SDDelay(1);
  
  
  for(int c = 0; c < 5; c++){      
      
    SSIDataPut(SSIOne, 255);
    while(SPIBusy&BIT4); // Hold while communication is still active.
    SPIChar = *((volatile int*) 0x40008008);
    
    }
  
  SDDelay(1);
  
}

//*************************************************************************************
//
// SD Send Operating Condition (CMD 58).
// This command reveals the operating condition of the card. 
// This command requires the proper CRC7 to be encoded in the command.
// 
//*************************************************************************************

 
void SDOCR (void){
  
  
  CMD(58,0,0x7E);
  
  SDDelay(1);
  
 
  for(int c = 0; c < 5; c++){
      
      
      SSIDataPut(SSIOne, 255);
      while(SPIBusy&BIT4); // Hold while communication is still active.
      SPIChar = *((volatile int*) 0x40008008);
      
    }
 
  SDDelay(1);
}

//*************************************************************************************
//
// SD Initialization procedure.
// After reset the card is initially in the inactive state. To activate the card, 
// The MSP should repeatedly send CMD1 and observe the response until a response of 0
// is recieved. This is accomplished by sending CMD 10 times. In order for the card to
// be activated, a minimum of 1 second must elapse while CMD1 is being sent.
//
//*************************************************************************************

void SDInit (void){
  
  for(int i = 0; i < 10; i++){
        
  
        
        CMD(1,0x40000000,0xFF);
        
  
        SDDelay(1);
        
             
        
        SSIDataPut(SSIOne, 255);
        while(SPIBusy&BIT4); // Hold while communication is still active.
        SPIChar = *((volatile int*) 0x40008008);
        SysCtlDelay(533333);
        SDDelay(1);
        } 

}

//*************************************************************************************
//
// SD Send CSD (CMD9).
// This function reveals the Card Status Register (CSD). 
// Refer to SD Specification for interpretation of response.
//
//*************************************************************************************

void send_CSD (void){ 
  
  
  CMD(9,0,0xFF);
  
  
  
  do{
    
      SSIDataPut(SSIOne, 255);
      while(SPIBusy&BIT4); // Hold while communication is still active.
      SPIChar = *((volatile int*) 0x40008008);
      
      
  }while(SPIChar != 0xFE);
    
    
  
  
 for(int c = 0; c < 18; c++){     
    
      
      SSIDataPut(SSIOne, 255);
      while(SPIBusy&BIT4); // Hold while communication is still active.
      SPIChar = *((volatile int*) 0x40008008);
      
      
      
    }
  
  
  SDDelay(1);
  
}

//*************************************************************************************
//
// SD Read Block (CMD17).
// This function reads one block of data from the SD card. 
// 1 block is defined as 512 bytes. 
// Refer to SD Specification for interpretation of response.
//
//*************************************************************************************

void read (uint32_t addr){

  
  CMD(18,addr,0xFF);
   
  
 
  
  
  do{
    
      SSIDataPut(SSIOne, 255);
      while(SPIBusy&BIT4); // Hold while communication is still active.
      SPIChar = *((volatile int*) 0x40008008);
      
  }while(SPIChar != 0xFE);
    
    
  
  for(int k = 0; k < 300; k++){ 
    for(int c = 0; c < 256; c++){     
    
        SSIDataPut(SSIOne, 255);
        while(SPIBusy&BIT4); // Hold while communication is still active.
        SPIChar = *((volatile int*) 0x40008008);
        temp = (uint16_t)SPIChar;
      
        SSIDataPut(SSIOne, 255);
        while(SPIBusy&BIT4); // Hold while communication is still active.
        SPIChar = (*((volatile int*) 0x40008008)) << 8;
        tftData = (uint16_t)SPIChar + temp; 
      
      
      
        dataWrite(tftData);
      
      
      /*UARTCharPut(0x4000C000,SPIChar);
      while(UARTBUSY&BIT3);
      */
      
      
     //SysCtlDelay(5);
    }
        SDDelay(2);
  }
  
  CMD(12,0,0xFF);
  SDDelay(1);
  
}


