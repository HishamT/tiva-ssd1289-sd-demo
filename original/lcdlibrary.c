#include <stdint.h>
#include <stdbool.h>
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/pin_map.h"
#include "inc/hw_ints.h"
#include "driverlib/cpu.h"
#include "driverlib/uart.h"
#include "lcdlibrary.h"
#include "SD.h"

uint16_t x0 = 0;
uint16_t x1 = 239;
uint16_t y0 = 0;
uint16_t y1 = 319;

uint16_t c = 0;

uint8_t k[2];
uint16_t K;


void commandWrite(uint8_t reg){
  
  //GPIOPinWrite(GPIOA, CS, LOW);
  GPIOPinWrite(GPIOE, RS, LOW);  
  GPIOPinWrite(GPIOE, WR, HIGH);  
  GPIOPinWrite(GPIOB, 0xFF, reg);  
  GPIOPinWrite(GPIOE, WR, LOW);
  //SysCtlDelay(533);  
  GPIOPinWrite(GPIOE, WR, HIGH);
  //GPIOPinWrite(GPIOA, CS, HIGH);
  
    
}

void dataWrite(uint16_t data){
  
  
  uint8_t dataB = (data & 0xFF);
  uint8_t dataC = (data & 0xF00) >> 4;
  uint8_t dataE = (data & 0xF000) >> 12;
  
   
  //GPIOPinWrite(GPIOA, CS, LOW);
  GPIOPinWrite(GPIOE, RS, HIGH);
  
  GPIOPinWrite(GPIOE, WR, HIGH);
  
  GPIOPinWrite(GPIOB, 0xFF, dataB);
  GPIOPinWrite(GPIOC, 0xF0, dataC);
  GPIOPinWrite(GPIOE, 0xF, dataE);
  
  GPIOPinWrite(GPIOE, WR, LOW);
  //SysCtlDelay(533);
  GPIOPinWrite(GPIOE, WR, HIGH);
  //GPIOPinWrite(GPIOA, CS, HIGH);
  
}



void dataAndCommandWrite(uint8_t reg, uint16_t data){
  
  commandWrite(reg);
  dataWrite(data);
  
  
}

void initialize(){
  
        GPIOPinWrite(GPIOA, RST, HIGH);
        SysCtlDelay(26665);
        GPIOPinWrite(GPIOA, RST, LOW);
        SysCtlDelay(79995);
        GPIOPinWrite(GPIOA, RST, HIGH);
        SysCtlDelay(79995);
        
        GPIOPinWrite(GPIOA, CS, LOW);
        
        dataAndCommandWrite(0x00,0x0001);
	dataAndCommandWrite(0x03,0xA8A4);
	dataAndCommandWrite(0x0C,0x0000);
	dataAndCommandWrite(0x0D,0x080C);
	dataAndCommandWrite(0x0E,0x2B00);
	dataAndCommandWrite(0x1E,0x00B7);
	dataAndCommandWrite(0x01,0x2B3F);
	dataAndCommandWrite(0x02,0x0600);
	dataAndCommandWrite(0x10,0x0000);
	dataAndCommandWrite(0x11,0x6070);
	dataAndCommandWrite(0x05,0x0000);
	dataAndCommandWrite(0x06,0x0000);
	dataAndCommandWrite(0x16,0xEF1C);
	dataAndCommandWrite(0x17,0x0003);
	dataAndCommandWrite(0x07,0x0233);
	dataAndCommandWrite(0x0B,0x0000);
	dataAndCommandWrite(0x0F,0x0000);
	dataAndCommandWrite(0x41,0x0000);
	dataAndCommandWrite(0x42,0x0000);
	dataAndCommandWrite(0x48,0x0000);
	dataAndCommandWrite(0x49,0x013F);
	dataAndCommandWrite(0x4A,0x0000);
	dataAndCommandWrite(0x4B,0x0000);
	dataAndCommandWrite(0x44,0xEF00);
	dataAndCommandWrite(0x45,0x0000);
	dataAndCommandWrite(0x46,0x013F);
	dataAndCommandWrite(0x30,0x0707);
	dataAndCommandWrite(0x31,0x0204);
	dataAndCommandWrite(0x32,0x0204);
	dataAndCommandWrite(0x33,0x0502);
	dataAndCommandWrite(0x34,0x0507);
	dataAndCommandWrite(0x35,0x0204);
	dataAndCommandWrite(0x36,0x0204);
	dataAndCommandWrite(0x37,0x0502);
	dataAndCommandWrite(0x3A,0x0302);
	dataAndCommandWrite(0x3B,0x0302);
	dataAndCommandWrite(0x23,0x0000);
	dataAndCommandWrite(0x24,0x0000);
	dataAndCommandWrite(0x25,0x8000);
	dataAndCommandWrite(0x4f,0x0000);
	dataAndCommandWrite(0x4e,0x0000);
        commandWrite(0x22);
       for (int x = 0; x < 76800; x++){
          dataWrite(0);
        }
      
       
       
        
     
        
        
       // GPIOPinWrite(GPIOA, CS, LOW);
        /*dataAndCommandWrite(0x44,(x1<<8)+x0);
	dataAndCommandWrite(0x45,y0);
	dataAndCommandWrite(0x46,y1);
	dataAndCommandWrite(0x4e,x0);
	dataAndCommandWrite(0x4f,y0);
	commandWrite(0x22);
        
        for (int x = 0; x < 576; x++){
          dataWrite(31);
        }
        
        drawMovingBox(x0, x1, y0, y1);
        */
        GPIOPinWrite(GPIOA, CS, HIGH);
        
  
}
  
void setParam (uint8_t x0, uint8_t x1, uint16_t y0, uint16_t y1){
  
        
        dataAndCommandWrite(0x44,(x1<<8)+x0);
	dataAndCommandWrite(0x45,y0);
	dataAndCommandWrite(0x46,y1);
	dataAndCommandWrite(0x4e,x0);
	dataAndCommandWrite(0x4f,y0);
	commandWrite(0x22);
  
}

void drawMovingBox(uint8_t x0, uint8_t x1, uint16_t y0, uint16_t y1){
  
  for(int j = 0; j < 296; j++){
    y1++;
    //y0++;
    setParam (x0, x1, y1, y1);
    for (int x = 0; x < 25; x++){
          dataWrite(31);
    }
    setParam (x0, x1, y0, y0);
    for (int x = 0; x < 25; x++){
          dataWrite(0xF800);
    }
    y0++;
    //y1++;
    SysCtlDelay(90090);
    
    
  }
  
  
  
  
  
}

void draw(){
  GPIOPinWrite(GPIOA, CS, LOW);
  setParam(0, 239, 0, 319);
  
  //for (int x = 0; x <300; x++){
    
    read(0);
    
  //}
 GPIOPinWrite(GPIOA, CS, HIGH);
}



  