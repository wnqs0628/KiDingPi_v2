#include "st7789v2.h"
#include "string.h"

/* 私有函数声明 */
static void ST7789V_Write_Cmd(uint8_t cmd);       // 写命令（DMA）
static void ST7789V_Write_Data(uint8_t *data, uint16_t len); // 写数据（DMA）
static void ST7789V_Delay_ms(uint32_t ms);        // 毫秒延时

/* SPI TX DMA传输完成标志（全局静态） */
static volatile uint8_t dma_tx_complete = 1;

/* ===================== 新增：偏移参数 ===================== */
// 默认偏移值（240x280屏常用Y偏移20，X偏移0）
static uint16_t g_x_offset = 0;  
static uint16_t g_y_offset = 20;

/**
 * @brief  DMA传输完成回调函数
 * @note   SPI1 TX DMA中断回调，需在stm32f4xx_it.c中开启对应DMA中断
 */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if(hspi->Instance == SPI1)
    {
        dma_tx_complete = 1; // 置位传输完成标志
    }
}

/**
 * @brief  写命令到ST7789V
 * @param  cmd: 要发送的命令字节
 * @retval None
 */
static void ST7789V_Write_Cmd(uint8_t cmd)
{
    dma_tx_complete = 0; // 清空传输完成标志
    
    // 硬件引脚控制：CS拉低（选中屏幕），DC拉低（命令模式）
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ST7789V_DC_PORT, ST7789V_DC_PIN, GPIO_PIN_RESET);
    
    // DMA方式发送命令
    HAL_SPI_Transmit_DMA(&ST7789V_SPI_HANDLE, &cmd, 1);
    
    // 等待DMA传输完成（轮询方式，简单可靠）
    while(dma_tx_complete == 0);
    
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_SET); // CS拉高（取消选中）
}

/**
 * @brief  DMA方式批量写数据到ST7789V
 * @param  data: 数据缓冲区指针
 * @param  len: 数据长度（字节数）
 * @retval None
 */
static void ST7789V_Write_Data(uint8_t *data, uint16_t len)
{
    if(len == 0 || data == NULL) return; // 空数据直接返回
    
    dma_tx_complete = 0; // 清空传输完成标志
    
    // 硬件引脚控制：CS拉低，DC拉高（数据模式）
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ST7789V_DC_PORT, ST7789V_DC_PIN, GPIO_PIN_SET);
    
    // DMA方式发送数据
    HAL_SPI_Transmit_DMA(&ST7789V_SPI_HANDLE, data, len);
    
    // 等待DMA传输完成
    while(dma_tx_complete == 0);
    
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_SET); // CS拉高
}

/**
 * @brief  毫秒级延时（基于HAL库）
 * @param  ms: 延时毫秒数
 * @retval None
 */
static void ST7789V_Delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}

/**
 * @brief  设置ST7789V显示窗口（指定坐标范围）
 * @param  x0: 起始X坐标
 * @param  y0: 起始Y坐标
 * @param  x1: 结束X坐标
 * @param  y1: 结束Y坐标
 * @retval None
 */
void ST7789V_SetAddrWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    uint8_t data_buf[4];
    
    // ========== 核心修改：叠加偏移值 ==========
    x0 += g_x_offset;
    y0 += g_y_offset;
    x1 += g_x_offset;
    y1 += g_y_offset;
    // ==========================================
    
    // 设置列地址范围（0x2A命令）
    ST7789V_Write_Cmd(0x2A);
    data_buf[0] = (x0 >> 8) & 0xFF; // X起始高8位
    data_buf[1] = x0 & 0xFF;        // X起始低8位
    data_buf[2] = (x1 >> 8) & 0xFF; // X结束高8位
    data_buf[3] = x1 & 0xFF;        // X结束低8位
    ST7789V_Write_Data(data_buf, 4);
    
    // 设置行地址范围（0x2B命令）
    ST7789V_Write_Cmd(0x2B);
    data_buf[0] = (y0 >> 8) & 0xFF; // Y起始高8位
    data_buf[1] = y0 & 0xFF;        // Y起始低8位
    data_buf[2] = (y1 >> 8) & 0xFF; // Y结束高8位
    data_buf[3] = y1 & 0xFF;        // Y结束低8位
    ST7789V_Write_Data(data_buf, 4);
    
    // 写入显存命令（0x2C），后续可连续写像素数据
    ST7789V_Write_Cmd(0x2C);
}

/**
 * @brief  全屏填充指定颜色
 * @param  color: RGB565格式的颜色值（16位）
 * @retval None
 */
void ST7789V_FillColor(uint16_t color)
{
    uint32_t pixel_num = ST7789V_WIDTH * ST7789V_HEIGHT; // 总像素数
    uint8_t color_buf[2];
    
    // 转换16位颜色为两个字节（高8位+低8位）
    color_buf[0] = (color >> 8) & 0xFF;
    color_buf[1] = color & 0xFF;
    
    // 设置全屏窗口
    ST7789V_SetAddrWindow(0, 0, ST7789V_WIDTH-1, ST7789V_HEIGHT-1);
    
    // 批量发送像素数据（减少CS引脚切换，提升效率）
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ST7789V_DC_PORT, ST7789V_DC_PIN, GPIO_PIN_SET);
    
    for(uint32_t i=0; i<pixel_num; i++)
    {
        dma_tx_complete = 0;
        HAL_SPI_Transmit_DMA(&ST7789V_SPI_HANDLE, color_buf, 2);
        while(dma_tx_complete == 0);
    }
    
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_SET);
}

/**
 * @brief  绘制单个像素点
 * @param  x: 像素X坐标（0~239）
 * @param  y: 像素Y坐标（0~279）
 * @param  color: RGB565颜色值
 * @retval None
 */
void ST7789V_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    // 坐标越界检查
    if(x >= ST7789V_WIDTH || y >= ST7789V_HEIGHT) return;
    
    uint8_t color_buf[2];
    color_buf[0] = (color >> 8) & 0xFF;
    color_buf[1] = color & 0xFF;
    
    // 设置单个像素窗口
    ST7789V_SetAddrWindow(x, y, x, y);
    // 写入像素颜色
    ST7789V_Write_Data(color_buf, 2);
}

/**
 * @brief  填充指定矩形区域为指定颜色
 * @param  x0: 区域起始X坐标
 * @param  y0: 区域起始Y坐标
 * @param  x1: 区域结束X坐标
 * @param  y1: 区域结束Y坐标
 * @param  color: 填充颜色（RGB565）
 * @retval None
 */
void ST7789V_FillArea(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
    // 坐标越界修正
    if(x0 > x1) { uint16_t tmp = x0; x0 = x1; x1 = tmp; }
    if(y0 > y1) { uint16_t tmp = y0; y0 = y1; y1 = tmp; }
    if(x1 >= ST7789V_WIDTH) x1 = ST7789V_WIDTH - 1;
    if(y1 >= ST7789V_HEIGHT) y1 = ST7789V_HEIGHT - 1;
    
    uint32_t pixel_num = (x1 - x0 + 1) * (y1 - y0 + 1); // 区域总像素数
    uint8_t color_buf[2] = {(color >> 8) & 0xFF, color & 0xFF};
    
    // 设置填充窗口
    ST7789V_SetAddrWindow(x0, y0, x1, y1);
    
    // 批量发送颜色数据（减少CS切换）
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ST7789V_DC_PORT, ST7789V_DC_PIN, GPIO_PIN_SET);
    
    for(uint32_t i=0; i<pixel_num; i++)
    {
        dma_tx_complete = 0;
        HAL_SPI_Transmit_DMA(&ST7789V_SPI_HANDLE, color_buf, 2);
        while(dma_tx_complete == 0);
    }
    
    HAL_GPIO_WritePin(ST7789V_CS_PORT, ST7789V_CS_PIN, GPIO_PIN_SET);
}

/**
 * @brief  ST7789V屏幕初始化（核心函数）
 * @retval None
 */
void ST7789V_Init(void)
{
    // 1. 硬件复位屏幕
    HAL_GPIO_WritePin(ST7789V_RST_PORT, ST7789V_RST_PIN, GPIO_PIN_RESET);
    ST7789V_Delay_ms(100); // 复位低电平保持100ms
    HAL_GPIO_WritePin(ST7789V_RST_PORT, ST7789V_RST_PIN, GPIO_PIN_SET);
    ST7789V_Delay_ms(100); // 复位后等待屏幕上电
    
    // 2. ST7789V寄存器初始化序列（适配240x280分辨率）
    ST7789V_Write_Cmd(0x11); // 退出睡眠模式
    ST7789V_Delay_ms(120);   // 等待睡眠退出
    
    ST7789V_Write_Cmd(0x36); // 设置内存访问模式（屏幕方向）
    uint8_t madctl = 0x00;   // 0x00=竖屏(240x280)，0xC0=横屏(280x240)，可根据需求修改
    ST7789V_Write_Data(&madctl, 1);
    
    ST7789V_Write_Cmd(0x3A); // 设置像素格式
    uint8_t pixfmt = 0x55;   // 0x55=16位RGB565格式（必须）
    ST7789V_Write_Data(&pixfmt, 1);
    
    // 屏幕驱动时序配置
    ST7789V_Write_Cmd(0xB2); // Porch控制
    uint8_t porch[5] = {0x0C, 0x0C, 0x00, 0x33, 0x33};
    ST7789V_Write_Data(porch, 5);
    
    ST7789V_Write_Cmd(0xB7); // GPIO配置
    uint8_t gpio = 0x35;
    ST7789V_Write_Data(&gpio, 1);
    
    ST7789V_Write_Cmd(0xBB); // VCOM电压配置
    uint8_t vcom = 0x19;
    ST7789V_Write_Data(&vcom, 1);
    
    ST7789V_Write_Cmd(0xC0); // LCM刷新率
    uint8_t lcm = 0x2C;
    ST7789V_Write_Data(&lcm, 1);
    
    ST7789V_Write_Cmd(0xC2); // VDV/VRH使能
    uint8_t vdv_en = 0x01;
    ST7789V_Write_Data(&vdv_en, 1);
    
    ST7789V_Write_Cmd(0xC3); // VRH电压
    uint8_t vrh = 0x12;
    ST7789V_Write_Data(&vrh, 1);
    
    ST7789V_Write_Cmd(0xC4); // VDV电压
    uint8_t vdv = 0x20;
    ST7789V_Write_Data(&vdv, 1);
    
    ST7789V_Write_Cmd(0xC6); // 帧率控制
    uint8_t framerate = 0x0F;
    ST7789V_Write_Data(&framerate, 1);
    
    ST7789V_Write_Cmd(0xD0); // 电源控制
    uint8_t power[2] = {0xA4, 0xA1};
    ST7789V_Write_Data(power, 2);
    
    // 伽马校正（提升显示效果）
    ST7789V_Write_Cmd(0xE0); // 正伽马
    uint8_t gamma_p[14] = {0xD0, 0x04, 0x0D, 0x11, 0x13, 0x2B, 0x3F, 0x54, 0x4C, 0x18, 0x0D, 0x0B, 0x1F, 0x23};
    ST7789V_Write_Data(gamma_p, 14);
    
    ST7789V_Write_Cmd(0xE1); // 负伽马
    uint8_t gamma_n[14] = {0xD0, 0x04, 0x0C, 0x11, 0x13, 0x2C, 0x3F, 0x44, 0x51, 0x2F, 0x1F, 0x1F, 0x20, 0x23};
    ST7789V_Write_Data(gamma_n, 14);
    
    ST7789V_Write_Cmd(0x21); // 关闭反显
    ST7789V_Write_Cmd(0x29); // 开启显示
    
    // 3. 初始化清屏（黑色）
    ST7789V_FillColor(ST7789V_BLACK);
}

/**
 * @brief  设置DMA传输完成标志（供外部调用）
 * @param  value: 1=完成，0=未完成
 * @retval None
 */
void ST7789V_Set_DMA_Flag(uint8_t value)
{
    dma_tx_complete = value;
}

/* ===================== 新增：偏移调整接口 ===================== */
/**
 * @brief  设置屏幕显示偏移值（可随时调整）
 * @param  x_offset: X轴偏移值（0~40，适配240x280屏）
 * @param  y_offset: Y轴偏移值（0~40，适配240x280屏）
 * @retval None
 */
void ST7789V_Set_Offset(uint16_t x_offset, uint16_t y_offset)
{
    g_x_offset = x_offset;
    g_y_offset = y_offset;
    
    // 清屏使偏移立即生效（可选，也可手动调用FillColor）
    ST7789V_FillColor(ST7789V_BLACK);
}

/**
 * @brief  获取当前屏幕偏移值
 * @param  x_offset: 存储X轴偏移的指针（非NULL）
 * @param  y_offset: 存储Y轴偏移的指针（非NULL）
 * @retval None
 */
void ST7789V_Get_Offset(uint16_t *x_offset, uint16_t *y_offset)
{
    if(x_offset != NULL) *x_offset = g_x_offset;
    if(y_offset != NULL) *y_offset = g_y_offset;
}

uint8_t ST7789V_Get_DMA_Flag(void)
{
    return dma_tx_complete;
}
