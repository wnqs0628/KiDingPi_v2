/**
  ******************************************************************************
  * @file    bmp280.h
  * @author  豆包编程助手
  * @brief   BMP280气压传感器驱动头文件
  ******************************************************************************
  */

#ifndef __BMP280_H
#define __BMP280_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"

/* BMP280 I2C地址定义 */
#define BMP280_I2C_ADDR_LOW      0x76 << 1  /* SDO接地时的I2C地址 */
#define BMP280_I2C_ADDR_HIGH     0x77 << 1  /* SDO接VDDIO时的I2C地址 */

/* BMP280寄存器地址定义 */
#define BMP280_REG_DIG_T1        0x88
#define BMP280_REG_DIG_T2        0x8A
#define BMP280_REG_DIG_T3        0x8C
#define BMP280_REG_DIG_P1        0x8E
#define BMP280_REG_DIG_P2        0x90
#define BMP280_REG_DIG_P3        0x92
#define BMP280_REG_DIG_P4        0x94
#define BMP280_REG_DIG_P5        0x96
#define BMP280_REG_DIG_P6        0x98
#define BMP280_REG_DIG_P7        0x9A
#define BMP280_REG_DIG_P8        0x9C
#define BMP280_REG_DIG_P9        0x9E
#define BMP280_REG_CHIP_ID       0xD0
#define BMP280_REG_VERSION       0xD1
#define BMP280_REG_SOFT_RESET    0xE0
#define BMP280_REG_STATUS        0xF3
#define BMP280_REG_CTRL_MEAS     0xF4
#define BMP280_REG_CONFIG        0xF5
#define BMP280_REG_PRESSURE_MSB  0xF7
#define BMP280_REG_PRESSURE_LSB  0xF8
#define BMP280_REG_PRESSURE_XLSB 0xF9
#define BMP280_REG_TEMPERATURE_MSB 0xFA
#define BMP280_REG_TEMPERATURE_LSB 0xFB
#define BMP280_REG_TEMPERATURE_XLSB 0xFC

/* BMP280 CHIP ID */
#define BMP280_CHIP_ID           0x58

/* BMP280 采样率定义 */
typedef enum {
    BMP280_OVERSAMPLING_SKIPPED = 0x00,
    BMP280_OVERSAMPLING_1X      = 0x01,
    BMP280_OVERSAMPLING_2X      = 0x02,
    BMP280_OVERSAMPLING_4X      = 0x03,
    BMP280_OVERSAMPLING_8X      = 0x04,
    BMP280_OVERSAMPLING_16X     = 0x05
} BMP280_Oversampling_t;

/* BMP280 工作模式定义 */
typedef enum {
    BMP280_MODE_SLEEP      = 0x00,
    BMP280_MODE_FORCED     = 0x01,
    BMP280_MODE_NORMAL     = 0x03
} BMP280_Mode_t;

/* BMP280 滤波器系数定义 */
typedef enum {
    BMP280_FILTER_OFF      = 0x00,
    BMP280_FILTER_2        = 0x01,
    BMP280_FILTER_4        = 0x02,
    BMP280_FILTER_8        = 0x03,
    BMP280_FILTER_16       = 0x04
} BMP280_Filter_t;

/* BMP280 待机时间定义 (仅适用于正常模式) */
typedef enum {
    BMP280_STANDBY_TIME_0_5_MS  = 0x00,
    BMP280_STANDBY_TIME_62_5_MS = 0x01,
    BMP280_STANDBY_TIME_125_MS  = 0x02,
    BMP280_STANDBY_TIME_250_MS  = 0x03,
    BMP280_STANDBY_TIME_500_MS  = 0x04,
    BMP280_STANDBY_TIME_1000_MS = 0x05,
    BMP280_STANDBY_TIME_2000_MS = 0x06,
    BMP280_STANDBY_TIME_4000_MS = 0x07
} BMP280_StandbyTime_t;

/* BMP280 设备结构体 */
typedef struct {
    I2C_HandleTypeDef *hi2c;       /* I2C句柄 */
    uint16_t i2c_addr;            /* I2C地址 */
    
    /* 校准参数 */
    uint16_t dig_T1;
    int16_t  dig_T2;
    int16_t  dig_T3;
    uint16_t dig_P1;
    int16_t  dig_P2;
    int16_t  dig_P3;
    int16_t  dig_P4;
    int16_t  dig_P5;
    int16_t  dig_P6;
    int16_t  dig_P7;
    int16_t  dig_P8;
    int16_t  dig_P9;
    
    int32_t t_fine;               /* 温度补偿值 */
    
    /* 配置参数 */
    BMP280_Oversampling_t temp_oversampling;
    BMP280_Oversampling_t press_oversampling;
    BMP280_Mode_t mode;
    BMP280_Filter_t filter;
    BMP280_StandbyTime_t standby_time;
} BMP280_Handle_t;

/* 函数声明 */
HAL_StatusTypeDef BMP280_Init(BMP280_Handle_t *dev, I2C_HandleTypeDef *hi2c, uint16_t i2c_addr);
HAL_StatusTypeDef BMP280_ReadChipID(BMP280_Handle_t *dev, uint8_t *chip_id);
HAL_StatusTypeDef BMP280_Reset(BMP280_Handle_t *dev);
HAL_StatusTypeDef BMP280_ReadCalibrationData(BMP280_Handle_t *dev);
HAL_StatusTypeDef BMP280_SetPowerMode(BMP280_Handle_t *dev, BMP280_Mode_t mode);
HAL_StatusTypeDef BMP280_SetSampling(BMP280_Handle_t *dev, BMP280_Oversampling_t temp_oversampling,
                                      BMP280_Oversampling_t press_oversampling, BMP280_Mode_t mode);
HAL_StatusTypeDef BMP280_SetFilter(BMP280_Handle_t *dev, BMP280_Filter_t filter);
HAL_StatusTypeDef BMP280_SetStandbyTime(BMP280_Handle_t *dev, BMP280_StandbyTime_t standby_time);
HAL_StatusTypeDef BMP280_ReadRawTemperature(BMP280_Handle_t *dev, int32_t *raw_temp);
HAL_StatusTypeDef BMP280_ReadRawPressure(BMP280_Handle_t *dev, int32_t *raw_press);
HAL_StatusTypeDef BMP280_ReadTemperature(BMP280_Handle_t *dev, float *temperature);
HAL_StatusTypeDef BMP280_ReadPressure(BMP280_Handle_t *dev, float *pressure);
HAL_StatusTypeDef BMP280_ReadTemperatureAndPressure(BMP280_Handle_t *dev, float *temperature, float *pressure);
float BMP280_CalculateAltitude(float pressure, float seaLevelPressure);

#ifdef __cplusplus
}
#endif

#endif /* __BMP280_H */    