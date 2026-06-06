#ifndef __SD_H__
#define __SD_H__

#define TRANS 0x40

#define BIT1 2
#define BIT3 8

#define BIT4 16

#define GPIOA 0x40004000

#define UARTBUSY *((volatile int*) 0x4000C018)


#define SPIBusy  *((volatile int*) 0x4000800C)

#define SSIOne 0x40008000


extern void SDDelay(uint16_t cyc);

extern void CMD (uint8_t CI, uint32_t arg, uint8_t crc7);
  
extern void SDReset(void);
 
extern void SDCMD8 (void);

extern void SDOCR (void);

extern void SDInit (void);

extern void send_CSD (void);

extern void read (uint32_t addr);



#endif