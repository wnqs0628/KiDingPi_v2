#ifndef __CST816_H
#define __CST816_H

#include "stm32f4xx_hal.h"

/* 硬件配置 */
#define CST816_I2C_HANDLE    hi2c1          // I2C1句柄（需在main.c中定义）
#define CST816_I2C_ADDR      0x15 << 1      // CST816 I2C地址（7位地址左移1位）

/* 引脚定义 */
#define CST816_TRST_GPIO_PORT GPIOA
#define CST816_TRST_PIN       GPIO_PIN_4
#define CST816_INT_GPIO_PORT  GPIOA
#define CST816_INT_PIN        GPIO_PIN_3

/* CST816寄存器地址 */
#define CST816_REG_CMD        0x00    // 命令寄存器
#define CST816_REG_DATA_LEN   0x01    // 数据长度寄存器
#define CST816_REG_DATA       0x02    // 数据寄存器
#define CST816_REG_VERSION    0xA7    // 版本号寄存器
#define CST816_REG_ID         0xA8    // 芯片ID寄存器

/* 触摸数据结构体 */
typedef struct {
    uint8_t touch_flag;       // 触摸标志（0：无触摸，1：有触摸）
    uint8_t touch_point_num;  // 触摸点数
    uint16_t x_pos;           // X坐标
    uint16_t y_pos;           // Y坐标
} CST816_TouchData_t;

/* 函数声明 */
// 初始化CST816
HAL_StatusTypeDef CST816_Init(void);

// 读取芯片版本号
HAL_StatusTypeDef CST816_ReadVersion(uint8_t *version);

// 读取芯片ID
HAL_StatusTypeDef CST816_ReadID(uint8_t *id);

// 读取触摸数据
HAL_StatusTypeDef CST816_ReadTouchData(CST816_TouchData_t *touch_data);

// 检查是否有触摸
uint8_t CST816_CheckTouch(void);

#endif /* __CST816_H */