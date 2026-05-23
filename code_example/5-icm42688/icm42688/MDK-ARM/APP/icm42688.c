#include "icm42688.h"
#include <math.h>

/* 私有函数声明 */
static HAL_StatusTypeDef ICM42688_WriteRegister(ICM42688_HandleTypeDef *hiicm, uint8_t reg, uint8_t data);
static HAL_StatusTypeDef ICM42688_ReadRegister(ICM42688_HandleTypeDef *hiicm, uint8_t reg, uint8_t *data);
static HAL_StatusTypeDef ICM42688_ReadRegisters(ICM42688_HandleTypeDef *hiicm, uint8_t reg, uint8_t *data, uint16_t length);
static void ICM42688_CalculateScaleFactors(ICM42688_HandleTypeDef *hiicm);

/**
 * @brief 初始化ICM42688传感器
 * @param hiicm: ICM42688句柄
 * @param hi2c: I2C句柄
 * @param gyroFS: 陀螺仪量程
 * @param accelFS: 加速度计量程
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_Init(ICM42688_HandleTypeDef *hiicm, I2C_HandleTypeDef *hi2c, 
                                ICM42688_Gyro_FS gyroFS, ICM42688_Accel_FS accelFS)
{
    HAL_StatusTypeDef status;
    uint8_t id;
    
    /* 保存参数 */
    hiicm->hi2c = hi2c;
    hiicm->deviceAddress = ICM42688_I2C_ADDRESS;
    hiicm->gyroFS = gyroFS;
    hiicm->accelFS = accelFS;
    
    /* 计算比例因子 */
    ICM42688_CalculateScaleFactors(hiicm);
    
    /* 软复位 */
    status = ICM42688_Reset(hiicm);
    if (status != HAL_OK) return status;
    
    HAL_Delay(100);
    
    /* 读取设备ID */
//    status = ICM42688_ReadID(hiicm, &id);
//    if (status != HAL_OK) return status;
//    
//    if (id != 0x47) {
//        return HAL_ERROR;
//    }
    
    /* 设置电源模式 - 启用陀螺仪和加速度计 */
    status = ICM42688_SetPowerMode(hiicm, 1);
    if (status != HAL_OK) return status;
    
    HAL_Delay(10);
    
    /* 配置陀螺仪量程 */
    status = ICM42688_WriteRegister(hiicm, ICM42688_GYRO_CONFIG0, (gyroFS << 5));
    if (status != HAL_OK) return status;
    
    /* 配置加速度计量程 */
    status = ICM42688_WriteRegister(hiicm, ICM42688_ACCEL_CONFIG0, (accelFS << 5));
    if (status != HAL_OK) return status;
    
    return HAL_OK;
}

/**
 * @brief 读取设备ID
 * @param hiicm: ICM42688句柄
 * @param id: 存储设备ID的变量指针
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_ReadID(ICM42688_HandleTypeDef *hiicm, uint8_t *id)
{
    return ICM42688_ReadRegister(hiicm, ICM42688_WHO_AM_I, id);
}

/**
 * @brief 软复位ICM42688
 * @param hiicm: ICM42688句柄
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_Reset(ICM42688_HandleTypeDef *hiicm)
{
    return ICM42688_WriteRegister(hiicm, ICM42688_DEVICE_CONFIG, 0x01);
}

/**
 * @brief 设置电源模式
 * @param hiicm: ICM42688句柄
 * @param enable: 1=启用，0=禁用
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_SetPowerMode(ICM42688_HandleTypeDef *hiicm, uint8_t enable)
{
    uint8_t data = 0;
    
    if (enable) {
        data = 0x0F;  // 启用陀螺仪和加速度计
    }
    
    return ICM42688_WriteRegister(hiicm, ICM42688_PWR_MGMT0, data);
}

/**
 * @brief 读取温度值
 * @param hiicm: ICM42688句柄
 * @param temperature: 存储温度值的变量指针(°C)
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_ReadTemperature(ICM42688_HandleTypeDef *hiicm, float *temperature)
{
    HAL_StatusTypeDef status;
    uint8_t buffer[2];
    int16_t rawTemp;
    
    status = ICM42688_ReadRegisters(hiicm, ICM42688_TEMP_DATA1, buffer, 2);
    if (status != HAL_OK) return status;
    
    rawTemp = (buffer[0] << 8) | buffer[1];
    *temperature = (float)rawTemp / 132.48 + 25.0;  // 转换为°C
    
    return HAL_OK;
}

/**
 * @brief 读取原始陀螺仪数据
 * @param hiicm: ICM42688句柄
 * @param gyroData: 存储陀螺仪数据的结构体指针
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_ReadGyroRaw(ICM42688_HandleTypeDef *hiicm, ICM42688_RawData *gyroData)
{
    HAL_StatusTypeDef status;
    uint8_t buffer[6];
    
    status = ICM42688_ReadRegisters(hiicm, ICM42688_GYRO_XOUT_H, buffer, 6);
    if (status != HAL_OK) return status;
    
    gyroData->x = (buffer[0] << 8) | buffer[1];
    gyroData->y = (buffer[2] << 8) | buffer[3];
    gyroData->z = (buffer[4] << 8) | buffer[5];
    
    return HAL_OK;
}

/**
 * @brief 读取原始加速度计数据
 * @param hiicm: ICM42688句柄
 * @param accelData: 存储加速度计数据的结构体指针
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_ReadAccelRaw(ICM42688_HandleTypeDef *hiicm, ICM42688_RawData *accelData)
{
    HAL_StatusTypeDef status;
    uint8_t buffer[6];
    
    status = ICM42688_ReadRegisters(hiicm, ICM42688_ACCEL_XOUT_H, buffer, 6);
    if (status != HAL_OK) return status;
    
    accelData->x = (buffer[0] << 8) | buffer[1];
    accelData->y = (buffer[2] << 8) | buffer[3];
    accelData->z = (buffer[4] << 8) | buffer[5];
    
    return HAL_OK;
}

/**
 * @brief 读取缩放后的陀螺仪数据(°/s)
 * @param hiicm: ICM42688句柄
 * @param gyroData: 存储陀螺仪数据的结构体指针
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_ReadGyroScaled(ICM42688_HandleTypeDef *hiicm, ICM42688_ScaledData *gyroData)
{
    HAL_StatusTypeDef status;
    ICM42688_RawData rawData;
    
    status = ICM42688_ReadGyroRaw(hiicm, &rawData);
    if (status != HAL_OK) return status;
    
    gyroData->x = (float)rawData.x * hiicm->gyroScaleFactor;
    gyroData->y = (float)rawData.y * hiicm->gyroScaleFactor;
    gyroData->z = (float)rawData.z * hiicm->gyroScaleFactor;
    
    return HAL_OK;
}

/**
 * @brief 读取缩放后的加速度计数据(g)
 * @param hiicm: ICM42688句柄
 * @param accelData: 存储加速度计数据的结构体指针
 * @retval HAL状态
 */
HAL_StatusTypeDef ICM42688_ReadAccelScaled(ICM42688_HandleTypeDef *hiicm, ICM42688_ScaledData *accelData)
{
    HAL_StatusTypeDef status;
    ICM42688_RawData rawData;
    
    status = ICM42688_ReadAccelRaw(hiicm, &rawData);
    if (status != HAL_OK) return status;
    
    accelData->x = (float)rawData.x * hiicm->accelScaleFactor;
    accelData->y = (float)rawData.y * hiicm->accelScaleFactor;
    accelData->z = (float)rawData.z * hiicm->accelScaleFactor;
    
    return HAL_OK;
}

/**
 * @brief 写入单个寄存器
 * @param hiicm: ICM42688句柄
 * @param reg: 寄存器地址
 * @param data: 要写入的数据
 * @retval HAL状态
 */
static HAL_StatusTypeDef ICM42688_WriteRegister(ICM42688_HandleTypeDef *hiicm, uint8_t reg, uint8_t data)
{
    uint8_t buffer[2];
    
    buffer[0] = reg;
    buffer[1] = data;
    
    return HAL_I2C_Master_Transmit(hiicm->hi2c, hiicm->deviceAddress, buffer, 2, 100);
}

/**
 * @brief 读取单个寄存器
 * @param hiicm: ICM42688句柄
 * @param reg: 寄存器地址
 * @param data: 存储读取数据的变量指针
 * @retval HAL状态
 */
static HAL_StatusTypeDef ICM42688_ReadRegister(ICM42688_HandleTypeDef *hiicm, uint8_t reg, uint8_t *data)
{
    return ICM42688_ReadRegisters(hiicm, reg, data, 1);
}

/**
 * @brief 读取多个寄存器
 * @param hiicm: ICM42688句柄
 * @param reg: 起始寄存器地址
 * @param data: 存储读取数据的缓冲区指针
 * @param length: 要读取的字节数
 * @retval HAL状态
 */
static HAL_StatusTypeDef ICM42688_ReadRegisters(ICM42688_HandleTypeDef *hiicm, uint8_t reg, uint8_t *data, uint16_t length)
{
    HAL_StatusTypeDef status;
    
    /* 发送寄存器地址 */
    status = HAL_I2C_Master_Transmit(hiicm->hi2c, hiicm->deviceAddress, &reg, 1, 100);
    if (status != HAL_OK) return status;
    
    /* 读取数据 */
    return HAL_I2C_Master_Receive(hiicm->hi2c, hiicm->deviceAddress, data, length, 100);
}

/**
 * @brief 计算比例因子
 * @param hiicm: ICM42688句柄
 */
static void ICM42688_CalculateScaleFactors(ICM42688_HandleTypeDef *hiicm)
{
    /* 计算陀螺仪比例因子(°/s/LSB) */
    switch (hiicm->gyroFS) {
        case GYRO_FS_2000_DPS:
            hiicm->gyroScaleFactor = 2000.0 / 32768.0;
            break;
        case GYRO_FS_1000_DPS:
            hiicm->gyroScaleFactor = 1000.0 / 32768.0;
            break;
        case GYRO_FS_500_DPS:
            hiicm->gyroScaleFactor = 500.0 / 32768.0;
            break;
        case GYRO_FS_250_DPS:
            hiicm->gyroScaleFactor = 250.0 / 32768.0;
            break;
        case GYRO_FS_125_DPS:
            hiicm->gyroScaleFactor = 125.0 / 32768.0;
            break;
        case GYRO_FS_62_5_DPS:
            hiicm->gyroScaleFactor = 62.5 / 32768.0;
            break;
        case GYRO_FS_31_25_DPS:
            hiicm->gyroScaleFactor = 31.25 / 32768.0;
            break;
        case GYRO_FS_15_625_DPS:
            hiicm->gyroScaleFactor = 15.625 / 32768.0;
            break;
        default:
            hiicm->gyroScaleFactor = 2000.0 / 32768.0;
            break;
    }
    
    /* 计算加速度计比例因子(g/LSB) */
    switch (hiicm->accelFS) {
        case ACCEL_FS_16_G:
            hiicm->accelScaleFactor = 16.0 / 32768.0;
            break;
        case ACCEL_FS_8_G:
            hiicm->accelScaleFactor = 8.0 / 32768.0;
            break;
        case ACCEL_FS_4_G:
            hiicm->accelScaleFactor = 4.0 / 32768.0;
            break;
        case ACCEL_FS_2_G:
            hiicm->accelScaleFactor = 2.0 / 32768.0;
            break;
        default:
            hiicm->accelScaleFactor = 16.0 / 32768.0;
            break;
    }
}    