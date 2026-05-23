#ifndef XPT2046_TOUCH_H
#define XPT2046_TOUCH_H
#include "stm32f4xx.h"
#include "gpio.h"
#define u8 uint8_t
#define u16 uint16_t
 
//触摸屏引脚定义
//#define XPT2046_MOSI PFout(9)
//#define XPT2046_MISO PBin(2)
//#define XPT2046_SCK PBout(1)
//#define XPT2046_CS  PFout(11)
//#define XPT2046_PEN PFin(10)
 #define XPT2046_MOSI_set HAL_GPIO_WritePin(GPIOB,GPIO_PIN_6,GPIO_PIN_SET)
 #define XPT2046_MOSI_reset HAL_GPIO_WritePin(GPIOB,GPIO_PIN_6,GPIO_PIN_RESET)
 #define XPT2046_SCK_set HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_SET)
 #define XPT2046_SCK_reset HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_RESET)
 #define XPT2046_CS_set HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_SET)
 #define XPT2046_CS_reset HAL_GPIO_WritePin(GPIOB,GPIO_PIN_5,GPIO_PIN_RESET)
 #define XPT2046_MISO HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_7)
#define XPT2046_IRQ HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_8)
//函数声明
void XPT2046_SPI_WriteOneByte(u8 cmd);
u8 XPT2046_ReadXY(void);
uint8_t XTP2046_Read_XY2(u16 *x,u16 *y);
 
//存放触摸屏信息的结构体
struct XPT2046_TOUCH
{
    u16 x0; //物理坐标x
    u16 y0; //物理坐标y
    u16 x;  //像素坐标x
    u16 y;  //像素坐标y
};
extern struct XPT2046_TOUCH xpt2046_touch;
#endif