#include <stdint.h>
#include <stdbool.h>

#define GPIOA 0x40004000
#define GPIOB 0x40005000
#define GPIOC 0x40006000
#define GPIOD 0x40007000
#define GPIOE 0x40024000

//LCD control pins: 
//      RS(CD):  E4 
//      WR:  E5 
//      RD:  D2 
//      CS:  A6 
//      RST: A7

#define RS 16
#define WR 32
#define RD 4
#define CS 64
#define RST 128

#define HIGH 255
#define LOW 0

#define BIT3 16
#define UARTBUSY *((volatile int*) 0x4000C090)

extern void commandWrite(uint8_t reg);

extern void dataWrite(uint16_t data);

extern void dataAndCommandWrite(uint8_t reg, uint16_t data);

extern void initialize();

extern void draw();

extern void drawMovingBox(uint8_t x0, uint8_t x1, uint16_t y0, uint16_t y1);

extern void setParam (uint8_t x0, uint8_t x1, uint16_t y0, uint16_t y1);
