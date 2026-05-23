#ifndef ICM42688_H
#define ICM42688_H

#include "stm32f4xx_hal.h"

/* ICM42688 器件地址 */
#define ICM42688_I2C_ADDRESS    0x68 << 1  // 7位地址左移1位

/* ICM42688 寄存器地址 */
#define ICM42688_WHO_AM_I       0x00
#define ICM42688_DEVICE_CONFIG  0x01
#define ICM42688_PWR_MGMT0      0x06
#define ICM42688_GYRO_CONFIG0   0x0F
#define ICM42688_ACCEL_CONFIG0  0x10
#define ICM42688_INT_CONFIG     0x14
#define ICM42688_INT_STATUS     0x16
#define ICM42688_TEMP_DATA1     0x1D
#define ICM42688_TEMP_DATA0     0x1E
#define ICM42688_GYRO_XOUT_H    0x1F
#define ICM42688_GYRO_XOUT_L    0x20
#define ICM42688_GYRO_YOUT_H    0x21
#define ICM42688_GYRO_YOUT_L    0x22
#define ICM42688_GYRO_ZOUT_H    0x23
#define ICM42688_GYRO_ZOUT_L    0x24
#define ICM42688_ACCEL_XOUT_H   0x25
#define ICM42688_ACCEL_XOUT_L   0x26
#define ICM42688_ACCEL_YOUT_H   0x27
#define ICM42688_ACCEL_YOUT_L   0x28
#define ICM42688_ACCEL_ZOUT_H   0x29
#define ICM42688_ACCEL_ZOUT_L   0x2A

/* 陀螺仪量程配置 */
typedef enum {
    GYRO_FS_2000_DPS = 0x00,
    GYRO_FS_1000_DPS = 0x01,
    GYRO_FS_500_DPS  = 0x02,
    GYRO_FS_250_DPS  = 0x03,
    GYRO_FS_125_DPS  = 0x04,
    GYRO_FS_62_5_DPS = 0x05,
    GYRO_FS_31_25_DPS = 0x06,
    GYRO_FS_15_625_DPS = 0x07
} ICM42688_Gyro_FS;

/* 加速度计量程配置 */
typedef enum {
    ACCEL_FS_16_G = 0x00,
    ACCEL_FS_8_G  = 0x01,
    ACCEL_FS_4_G  = 0x02,
    ACCEL_FS_2_G  = 0x03
} ICM42688_Accel_FS;

/* 传感器数据结构 */
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} ICM42688_RawData;

typedef struct {
    float x;
    float y;
    float z;
} ICM42688_ScaledData;

typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint16_t deviceAddress;
    ICM42688_Gyro_FS gyroFS;
    ICM42688_Accel_FS accelFS;
    float gyroScaleFactor;
    float accelScaleFactor;
} ICM42688_HandleTypeDef;

/* 函数声明 */
HAL_StatusTypeDef ICM42688_Init(ICM42688_HandleTypeDef *hiicm, I2C_HandleTypeDef *hi2c, 
                                ICM42688_Gyro_FS gyroFS, ICM42688_Accel_FS accelFS);
HAL_StatusTypeDef ICM42688_ReadID(ICM42688_HandleTypeDef *hiicm, uint8_t *id);
HAL_StatusTypeDef ICM42688_Reset(ICM42688_HandleTypeDef *hiicm);
HAL_StatusTypeDef ICM42688_SetPowerMode(ICM42688_HandleTypeDef *hiicm, uint8_t enable);
HAL_StatusTypeDef ICM42688_ReadTemperature(ICM42688_HandleTypeDef *hiicm, float *temperature);
HAL_StatusTypeDef ICM42688_ReadGyroRaw(ICM42688_HandleTypeDef *hiicm, ICM42688_RawData *gyroData);
HAL_StatusTypeDef ICM42688_ReadAccelRaw(ICM42688_HandleTypeDef *hiicm, ICM42688_RawData *accelData);
HAL_StatusTypeDef ICM42688_ReadGyroScaled(ICM42688_HandleTypeDef *hiicm, ICM42688_ScaledData *gyroData);
HAL_StatusTypeDef ICM42688_ReadAccelScaled(ICM42688_HandleTypeDef *hiicm, ICM42688_ScaledData *accelData);

#endif /* ICM42688_H */    