#ifndef ST7789V_H
#define ST7789V_H

#include "stm32f4xx_hal.h"

/* 屏幕分辨率定义 */
#define ST7789V_WIDTH  240
#define ST7789V_HEIGHT 280

/* 引脚定义（根据你的硬件修改） */
#define ST7789V_CS_PIN    GPIO_PIN_4
#define ST7789V_CS_PORT   GPIOB
#define ST7789V_DC_PIN    GPIO_PIN_5
#define ST7789V_DC_PORT   GPIOB
#define ST7789V_RST_PIN   GPIO_PIN_6
#define ST7789V_RST_PORT  GPIOB

/* SPI DMA 相关定义 */
#define ST7789V_SPI_HANDLE hspi1
#define ST7789V_DMA_HANDLE hdma_spi1_tx

/* 外部声明SPI句柄（由CubeMX生成） */
extern SPI_HandleTypeDef ST7789V_SPI_HANDLE;
extern DMA_HandleTypeDef ST7789V_DMA_HANDLE;

/* 颜色定义（RGB565格式） */
#define ST7789V_BLACK     0x0000
#define ST7789V_WHITE     0xFFFF
#define ST7789V_RED       0xF800
#define ST7789V_GREEN     0x07E0
#define ST7789V_BLUE      0x001F
#define ST7789V_YELLOW    0xFFE0
#define ST7789V_MAGENTA   0xF81F
#define ST7789V_CYAN      0x07FF

/* 核心驱动函数声明 */
void ST7789V_Init(void);                          // 屏幕初始化
void ST7789V_SetAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1); // 设置显示窗口
void ST7789V_FillColor(uint16_t color);           // 全屏填充指定颜色
void ST7789V_DrawPixel(uint16_t x, uint16_t y, uint16_t color); // 绘制单个像素点
void ST7789V_FillArea(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color); // 填充指定区域
void ST7789V_Set_DMA_Flag(uint8_t value);/* 新增：DMA传输完成标志的访问接口 */
uint8_t ST7789V_Get_DMA_Flag(void);
#endif /* ST7789V_H */