#ifndef __OLED_H
#define __OLED_H

#include "stm32f4xx.h"

#define OLED_ADDRESS 0x78  // OLED I2C??

// OLED????
#define OLED_CMD  0x00
#define OLED_DATA 0x40

void OLED_Init(void);
void OLED_Clear(void);
void OLED_DisplayOn(void);
void OLED_DisplayOff(void);
void OLED_SetPos(uint8_t x, uint8_t y);
void OLED_ShowChar(uint8_t x, uint8_t y, char chr);
void OLED_ShowString(uint8_t x, uint8_t y, char *str);
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len);
void OLED_ShowFloat(uint8_t x, uint8_t y, float num, uint8_t prec);

#endif
