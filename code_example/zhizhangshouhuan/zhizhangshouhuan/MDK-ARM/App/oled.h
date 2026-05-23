#ifndef _oled_H
#define _oled_H

#include "stdint.h"
#include "math.h"


#define SIZE 16
#define XLevelL		0x00
#define XLevelH		0x10
#define Max_Column	128
#define Max_Row		64
#define	Brightness	0xFF 
#define X_WIDTH 	128
#define Y_WIDTH 	64

#define OLED_CMD  0	//写命令
#define OLED_DATA 1	//写数据


//OLED控制用函数
void OLED_WR_Byte(uint8_t dat,uint8_t cmd);	    
void OLED_Display_On(void);
void OLED_Display_Off(void);
void OLED_Set_Pos(unsigned char x, unsigned char y);	   							   		    
void OLED_Init(void);
void OLED_Refresh_Gram(void);
void OLED_Clear(void);
void OLED_DrawPoint(uint8_t x,uint8_t y,uint8_t t);
void OLED_Fill(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2,uint8_t dot);
void OLED_Fill_rectangle(uint8_t x0,uint8_t y0,uint8_t width,uint8_t height,uint8_t color);
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,uint8_t color);
void OLED_DrawRectangle(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint8_t color);
void OLED_Draw_Circle(uint8_t x0,uint8_t y0,uint8_t r,uint8_t color);
void OLED_Draw_Bigpoint(uint8_t x0,uint8_t y0,uint8_t color);
void OLED_Draw_vline(uint8_t x0,uint8_t y0,uint8_t len,uint8_t color);
void OLED_Draw_hline(uint8_t x0,uint8_t y0,uint8_t len,uint8_t color);
void OLED_Fill_circle(uint8_t x0,uint8_t y0,uint8_t r,uint8_t color);
void OLED_Draw_ellipse(uint8_t x0, uint8_t y0, uint8_t rx, uint8_t ry,uint8_t color);
void OLED_ShowChar(uint8_t x,uint8_t y,uint8_t chr,uint8_t size,uint8_t mode);
void OLED_ShowNum(uint8_t x,uint8_t y,uint32_t num,uint8_t len,uint8_t size);
void OLED_ShowString(uint8_t x,uint8_t y,const uint8_t *p,uint8_t size); 
void OLED_ShowFontHZ(uint8_t x,uint8_t y,uint8_t pos,uint8_t size,uint8_t mode);
void OLED_DrawBMP(uint8_t x0, uint8_t y0,uint8_t x1, uint8_t y1,uint8_t BMP[]);
void drawLine(int x0, int y0, int x1, int y1,int mode);

#endif
