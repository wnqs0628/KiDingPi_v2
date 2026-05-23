#include "cst816.h"
#include "gpio.h"
#include "i2c.h"
#include <string.h>

/**
 * @brief  CST816硬件复位
 * @note   TRST引脚拉低后拉高完成复位
 * @retval None
 */
static void CST816_Reset(void)
{
    // TRST拉低（复位）
    HAL_GPIO_WritePin(CST816_TRST_GPIO_PORT, CST816_TRST_PIN, GPIO_PIN_RESET);
    HAL_Delay(10);  // 保持复位10ms
    
    // TRST拉高（释放复位）
    HAL_GPIO_WritePin(CST816_TRST_GPIO_PORT, CST816_TRST_PIN, GPIO_PIN_SET);
    HAL_Delay(50);  // 等待芯片启动
}

/**
 * @brief  I2C写寄存器
 * @param  reg: 寄存器地址
 * @param  data: 要写入的数据
 * @retval HAL状态
 */
static HAL_StatusTypeDef CST816_I2C_WriteReg(uint8_t reg, uint8_t data)
{
    return HAL_I2C_Mem_Write(&CST816_I2C_HANDLE, CST816_I2C_ADDR, reg, 
                            I2C_MEMADD_SIZE_8BIT, &data, 1, 100);
}

/**
 * @brief  I2C读寄存器
 * @param  reg: 寄存器地址
 * @param  data: 读取到的数据缓冲区
 * @param  len: 读取长度
 * @retval HAL状态
 */
static HAL_StatusTypeDef CST816_I2C_ReadReg(uint8_t reg, uint8_t *data, uint16_t len)
{
    return HAL_I2C_Mem_Read(&CST816_I2C_HANDLE, CST816_I2C_ADDR, reg, 
                           I2C_MEMADD_SIZE_8BIT, data, len, 100);
}

/**
 * @brief  初始化CST816触摸芯片
 * @retval HAL状态
 */
HAL_StatusTypeDef CST816_Init(void)
{
    uint8_t chip_id = 0;
    
    // 硬件复位
    CST816_Reset();
    
    // 读取芯片ID验证通信
    if (CST816_ReadID(&chip_id) != HAL_OK)
    {
        return chip_id;
    }
    
    // CST816的芯片ID为0x16，验证ID
    if (chip_id != 0x16)
    {
        return chip_id;
    }
    
    return HAL_OK;
}

/**
 * @brief  读取CST816版本号
 * @param  version: 版本号缓冲区
 * @retval HAL状态
 */
HAL_StatusTypeDef CST816_ReadVersion(uint8_t *version)
{
    return CST816_I2C_ReadReg(CST816_REG_VERSION, version, 1);
}

/**
 * @brief  读取CST816芯片ID
 * @param  id: 芯片ID缓冲区
 * @retval HAL状态
 */
HAL_StatusTypeDef CST816_ReadID(uint8_t *id)
{
    return CST816_I2C_ReadReg(CST816_REG_ID, id, 1);
}

/**
 * @brief  读取触摸数据
 * @param  touch_data: 触摸数据结构体
 * @retval HAL状态
 */
HAL_StatusTypeDef CST816_ReadTouchData(CST816_TouchData_t *touch_data)
{
    uint8_t data[6] = {0};
    HAL_StatusTypeDef ret;
    
    // 清空触摸数据
    memset(touch_data, 0, sizeof(CST816_TouchData_t));
    
    // 读取6字节触摸数据
    ret = CST816_I2C_ReadReg(CST816_REG_DATA, data, 6);
    if (ret != HAL_OK)
    {
        return ret;
    }
    
    // 解析触摸数据
    touch_data->touch_flag = (data[0] & 0x80) ? 0 : 1;  // 0x80为释放标志
    touch_data->touch_point_num = data[0] & 0x0F;        // 触摸点数
    
    if (touch_data->touch_flag == 1 && touch_data->touch_point_num > 0)
    {
        // 解析X/Y坐标（12位）
        touch_data->x_pos = ((uint16_t)(data[1] & 0x0F) << 8) | data[2];
        touch_data->y_pos = ((uint16_t)(data[3] & 0x0F) << 8) | data[4];
    }
    
    return HAL_OK;
}

/**
 * @brief  检查是否有触摸（通过INT引脚）
 * @retval 0: 无触摸 1: 有触摸
 */
uint8_t CST816_CheckTouch(void)
{
    // INT引脚低电平表示有触摸
    return (HAL_GPIO_ReadPin(CST816_INT_GPIO_PORT, CST816_INT_PIN) == GPIO_PIN_RESET) ? 1 : 0;
}