/**
  ******************************************************************************
  * @file    bmp280.c
  * @author  豆包编程助手
  * @brief   BMP280气压传感器驱动实现文件
  ******************************************************************************
  */

#include "bmp280.h"
#include <math.h>

/**
  * @brief  初始化BMP280设备
  * @param  dev: BMP280设备结构体指针
  * @param  hi2c: I2C句柄指针
  * @param  i2c_addr: I2C地址
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_Init(BMP280_Handle_t *dev, I2C_HandleTypeDef *hi2c, uint16_t i2c_addr)
{
    HAL_StatusTypeDef status;
    uint8_t chip_id;
    
    /* 保存I2C句柄和地址 */
    dev->hi2c = hi2c;
    dev->i2c_addr = i2c_addr;
    
    /* 读取芯片ID以验证连接 */
    status = BMP280_ReadChipID(dev, &chip_id);
    if (status != HAL_OK || chip_id != BMP280_CHIP_ID) {
        return HAL_ERROR;
    }
    
    /* 软复位 */
    status = BMP280_Reset(dev);
    if (status != HAL_OK) {
        return HAL_ERROR;
    }
    
    /* 等待复位完成 */
    HAL_Delay(50);
    
    /* 读取校准数据 */
    status = BMP280_ReadCalibrationData(dev);
    if (status != HAL_OK) {
        return HAL_ERROR;
    }
    
    /* 设置默认配置 */
    dev->temp_oversampling = BMP280_OVERSAMPLING_2X;
    dev->press_oversampling = BMP280_OVERSAMPLING_16X;
    dev->mode = BMP280_MODE_NORMAL;
    dev->filter = BMP280_FILTER_4;
    dev->standby_time = BMP280_STANDBY_TIME_62_5_MS;
    
    /* 应用配置 */
    status = BMP280_SetSampling(dev, dev->temp_oversampling, dev->press_oversampling, dev->mode);
    if (status != HAL_OK) {
        return HAL_ERROR;
    }
    
    status = BMP280_SetFilter(dev, dev->filter);
    if (status != HAL_OK) {
        return HAL_ERROR;
    }
    
    status = BMP280_SetStandbyTime(dev, dev->standby_time);
    if (status != HAL_OK) {
        return HAL_ERROR;
    }
    
    return HAL_OK;
}

/**
  * @brief  读取BMP280芯片ID
  * @param  dev: BMP280设备结构体指针
  * @param  chip_id: 芯片ID存储地址
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadChipID(BMP280_Handle_t *dev, uint8_t *chip_id)
{
    return HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_CHIP_ID, 1, chip_id, 1, 100);
}

/**
  * @brief  软复位BMP280
  * @param  dev: BMP280设备结构体指针
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_Reset(BMP280_Handle_t *dev)
{
    uint8_t reset_value = 0xB6; /* 软复位命令 */
    return HAL_I2C_Mem_Write(dev->hi2c, dev->i2c_addr, BMP280_REG_SOFT_RESET, 1, &reset_value, 1, 100);
}

/**
  * @brief  读取BMP280校准数据
  * @param  dev: BMP280设备结构体指针
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadCalibrationData(BMP280_Handle_t *dev)
{
    HAL_StatusTypeDef status;
    uint8_t buffer[24];
    
    /* 读取校准数据 */
    status = HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_DIG_T1, 1, buffer, 24, 100);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 解析温度校准数据 */
    dev->dig_T1 = (uint16_t)(buffer[0] | (buffer[1] << 8));
    dev->dig_T2 = (int16_t)(buffer[2] | (buffer[3] << 8));
    dev->dig_T3 = (int16_t)(buffer[4] | (buffer[5] << 8));
    
    /* 解析气压校准数据 */
    dev->dig_P1 = (uint16_t)(buffer[6] | (buffer[7] << 8));
    dev->dig_P2 = (int16_t)(buffer[8] | (buffer[9] << 8));
    dev->dig_P3 = (int16_t)(buffer[10] | (buffer[11] << 8));
    dev->dig_P4 = (int16_t)(buffer[12] | (buffer[13] << 8));
    dev->dig_P5 = (int16_t)(buffer[14] | (buffer[15] << 8));
    dev->dig_P6 = (int16_t)(buffer[16] | (buffer[17] << 8));
    dev->dig_P7 = (int16_t)(buffer[18] | (buffer[19] << 8));
    dev->dig_P8 = (int16_t)(buffer[20] | (buffer[21] << 8));
    dev->dig_P9 = (int16_t)(buffer[22] | (buffer[23] << 8));
    
    return HAL_OK;
}

/**
  * @brief  设置BMP280电源模式
  * @param  dev: BMP280设备结构体指针
  * @param  mode: 电源模式
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_SetPowerMode(BMP280_Handle_t *dev, BMP280_Mode_t mode)
{
    uint8_t ctrl_meas;
    HAL_StatusTypeDef status;
    
    /* 读取当前配置 */
    status = HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_CTRL_MEAS, 1, &ctrl_meas, 1, 100);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 设置模式位 */
    ctrl_meas &= ~0x03;
    ctrl_meas |= mode;
    
    /* 写入新配置 */
    status = HAL_I2C_Mem_Write(dev->hi2c, dev->i2c_addr, BMP280_REG_CTRL_MEAS, 1, &ctrl_meas, 1, 100);
    if (status == HAL_OK) {
        dev->mode = mode;
    }
    
    return status;
}

/**
  * @brief  设置BMP280采样配置
  * @param  dev: BMP280设备结构体指针
  * @param  temp_oversampling: 温度过采样率
  * @param  press_oversampling: 气压过采样率
  * @param  mode: 工作模式
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_SetSampling(BMP280_Handle_t *dev, BMP280_Oversampling_t temp_oversampling,
                                      BMP280_Oversampling_t press_oversampling, BMP280_Mode_t mode)
{
    uint8_t ctrl_meas = 0;
    HAL_StatusTypeDef status;
    
    /* 构建控制测量寄存器值 */
    ctrl_meas |= (temp_oversampling << 5);
    ctrl_meas |= (press_oversampling << 2);
    ctrl_meas |= mode;
    
    /* 写入新配置 */
    status = HAL_I2C_Mem_Write(dev->hi2c, dev->i2c_addr, BMP280_REG_CTRL_MEAS, 1, &ctrl_meas, 1, 100);
    if (status == HAL_OK) {
        dev->temp_oversampling = temp_oversampling;
        dev->press_oversampling = press_oversampling;
        dev->mode = mode;
    }
    
    return status;
}

/**
  * @brief  设置BMP280滤波器配置
  * @param  dev: BMP280设备结构体指针
  * @param  filter: 滤波器系数
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_SetFilter(BMP280_Handle_t *dev, BMP280_Filter_t filter)
{
    uint8_t config = 0;
    HAL_StatusTypeDef status;
    
    /* 读取当前配置 */
    status = HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_CONFIG, 1, &config, 1, 100);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 设置滤波器位 */
    config &= ~(0x07 << 2);
    config |= (filter << 2);
    
    /* 写入新配置 */
    status = HAL_I2C_Mem_Write(dev->hi2c, dev->i2c_addr, BMP280_REG_CONFIG, 1, &config, 1, 100);
    if (status == HAL_OK) {
        dev->filter = filter;
    }
    
    return status;
}

/**
  * @brief  设置BMP280待机时间(仅适用于正常模式)
  * @param  dev: BMP280设备结构体指针
  * @param  standby_time: 待机时间
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_SetStandbyTime(BMP280_Handle_t *dev, BMP280_StandbyTime_t standby_time)
{
    uint8_t config = 0;
    HAL_StatusTypeDef status;
    
    /* 读取当前配置 */
    status = HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_CONFIG, 1, &config, 1, 100);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 设置待机时间位 */
    config &= ~0x07;
    config |= standby_time;
    
    /* 写入新配置 */
    status = HAL_I2C_Mem_Write(dev->hi2c, dev->i2c_addr, BMP280_REG_CONFIG, 1, &config, 1, 100);
    if (status == HAL_OK) {
        dev->standby_time = standby_time;
    }
    
    return status;
}

/**
  * @brief  读取原始温度值
  * @param  dev: BMP280设备结构体指针
  * @param  raw_temp: 原始温度值存储地址
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadRawTemperature(BMP280_Handle_t *dev, int32_t *raw_temp)
{
    HAL_StatusTypeDef status;
    uint8_t buffer[3];
    
    /* 读取温度数据 */
    status = HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_TEMPERATURE_MSB, 1, buffer, 3, 100);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 合并数据 */
    *raw_temp = ((int32_t)buffer[0] << 12) | ((int32_t)buffer[1] << 4) | ((buffer[2] >> 4) & 0x0F);
    
    return HAL_OK;
}

/**
  * @brief  读取原始气压值
  * @param  dev: BMP280设备结构体指针
  * @param  raw_press: 原始气压值存储地址
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadRawPressure(BMP280_Handle_t *dev, int32_t *raw_press)
{
    HAL_StatusTypeDef status;
    uint8_t buffer[3];
    
    /* 读取气压数据 */
    status = HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, BMP280_REG_PRESSURE_MSB, 1, buffer, 3, 100);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 合并数据 */
    *raw_press = ((int32_t)buffer[0] << 12) | ((int32_t)buffer[1] << 4) | ((buffer[2] >> 4) & 0x0F);
    
    return HAL_OK;
}

/**
  * @brief  读取并计算温度值(摄氏度)
  * @param  dev: BMP280设备结构体指针
  * @param  temperature: 温度值存储地址(摄氏度)
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadTemperature(BMP280_Handle_t *dev, float *temperature)
{
    HAL_StatusTypeDef status;
    int32_t raw_temp;
    int32_t var1, var2, T;
    
    /* 读取原始温度 */
    status = BMP280_ReadRawTemperature(dev, &raw_temp);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 温度补偿计算 */
    var1 = ((((raw_temp >> 3) - ((int32_t)dev->dig_T1 << 1))) * ((int32_t)dev->dig_T2)) >> 11;
    var2 = (((((raw_temp >> 4) - ((int32_t)dev->dig_T1)) * ((raw_temp >> 4) - ((int32_t)dev->dig_T1))) >> 12) * ((int32_t)dev->dig_T3)) >> 14;
    dev->t_fine = var1 + var2;
    T = (dev->t_fine * 5 + 128) >> 8;
    *temperature = (float)T / 100.0f;
    
    return HAL_OK;
}

/**
  * @brief  读取并计算气压值(百帕)
  * @param  dev: BMP280设备结构体指针
  * @param  pressure: 气压值存储地址(百帕)
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadPressure(BMP280_Handle_t *dev, float *pressure)
{
    HAL_StatusTypeDef status;
    int32_t raw_press;
    int64_t var1, var2, p;
    
    /* 先读取温度以获取t_fine值 */
    status = BMP280_ReadTemperature(dev, NULL);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 读取原始气压 */
    status = BMP280_ReadRawPressure(dev, &raw_press);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 气压补偿计算 */
    var1 = ((int64_t)dev->t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)dev->dig_P6;
    var2 = var2 + ((var1 * (int64_t)dev->dig_P5) << 17);
    var2 = var2 + (((int64_t)dev->dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)dev->dig_P3) >> 8) + ((var1 * (int64_t)dev->dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)dev->dig_P1) >> 33;
    
    if (var1 == 0) {
        return HAL_ERROR; /* 避免除以零 */
    }
    
    p = 1048576 - raw_press;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)dev->dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)dev->dig_P8) * p) >> 19;
    
    p = ((p + var1 + var2) >> 8) + (((int64_t)dev->dig_P7) << 4);
    *pressure = (float)p / 256.0f / 100.0f; /* 转换为百帕(hPa) */
    
    return HAL_OK;
}

/**
  * @brief  同时读取并计算温度和气压值
  * @param  dev: BMP280设备结构体指针
  * @param  temperature: 温度值存储地址(摄氏度)
  * @param  pressure: 气压值存储地址(百帕)
  * @retval HAL状态
  */
HAL_StatusTypeDef BMP280_ReadTemperatureAndPressure(BMP280_Handle_t *dev, float *temperature, float *pressure)
{
    HAL_StatusTypeDef status;
    int32_t raw_temp, raw_press;
    int64_t var1, var2, p;
    int32_t T;
    
    /* 读取原始温度和气压 */
    status = BMP280_ReadRawTemperature(dev, &raw_temp);
    if (status != HAL_OK) {
        return status;
    }
    
    status = BMP280_ReadRawPressure(dev, &raw_press);
    if (status != HAL_OK) {
        return status;
    }
    
    /* 温度补偿计算 */
    var1 = ((((raw_temp >> 3) - ((int32_t)dev->dig_T1 << 1))) * ((int32_t)dev->dig_T2)) >> 11;
    var2 = (((((raw_temp >> 4) - ((int32_t)dev->dig_T1)) * ((raw_temp >> 4) - ((int32_t)dev->dig_T1))) >> 12) * ((int32_t)dev->dig_T3)) >> 14;
    dev->t_fine = var1 + var2;
    T = (dev->t_fine * 5 + 128) >> 8;
    *temperature = (float)T / 100.0f;
    
    /* 气压补偿计算 */
    var1 = ((int64_t)dev->t_fine) - 128000;
    var2 = var1 * var1 * (int64_t)dev->dig_P6;
    var2 = var2 + ((var1 * (int64_t)dev->dig_P5) << 17);
    var2 = var2 + (((int64_t)dev->dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)dev->dig_P3) >> 8) + ((var1 * (int64_t)dev->dig_P2) << 12);
    var1 = (((((int64_t)1) << 47) + var1)) * ((int64_t)dev->dig_P1) >> 33;
    
    if (var1 == 0) {
        return HAL_ERROR; /* 避免除以零 */
    }
    
    p = 1048576 - raw_press;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)dev->dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)dev->dig_P8) * p) >> 19;
    
    p = ((p + var1 + var2) >> 8) + (((int64_t)dev->dig_P7) << 4);
    *pressure = (float)p / 256.0f / 100.0f; /* 转换为百帕(hPa) */
    
    return HAL_OK;
}

/**
  * @brief  根据气压计算海拔高度
  * @param  pressure: 气压值(百帕)
  * @param  seaLevelPressure: 海平面气压值(百帕)，标准大气压为1013.25hPa
  * @retval 海拔高度(米)
  */
float BMP280_CalculateAltitude(float pressure, float seaLevelPressure)
{
    return 44330.0f * (1.0f - pow(pressure / seaLevelPressure, 0.1903f));
}    