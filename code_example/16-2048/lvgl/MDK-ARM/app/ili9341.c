#include "ili9341.h"
#include "string.h"
#include "fonts.h"
_lcd_dev lcddev;

/**
 * @brief  发送命令到ST7789显示屏
 * @param  cmd: 要发送的命令字节
 * @note   发送命令时，DC引脚需要置低，CS引脚先置低后置高
 * @retval None
 */
void LCD_SendCmd(uint8_t cmd)
{
    LCD_DC_Clr();    // 命令模式
    LCD_CS_Clr();    // 片选使能
    
    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
    
    LCD_CS_Set();    // 片选禁用
}

/**
 * @brief  发送数据到ST7789显示屏
 * @param  data: 要发送的数据字节
 * @note   发送数据时，DC引脚需要置高，CS引脚先置低后置高
 * @retval None
 */
void LCD_SendData(uint8_t data)
{
    LCD_DC_Set();    // 数据模式
    LCD_CS_Clr();    // 片选使能
    
    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);
    
    LCD_CS_Set();    // 片选禁用
}

/**
 * @brief  向LCD写入寄存器和数据
 * @param  reg: 寄存器地址
 * @param  data: 要写入的数据
 * @retval None
 */
void LCD_WriteReg(uint8_t reg, uint16_t data)
{
    LCD_SendCmd(reg);
    LCD_SendData(data);
}

/**
 * @brief  准备向LCD GRAM写入数据
 * @note   在写入像素数据之前需要调用此函数
 * @param  None
 * @retval None
 */
void LCD_WriteRAM_Prepare(void)
{
    LCD_SendCmd(lcddev.wramcmd);
}

/**
 * @brief  向LCD写入16位数据
 * @param  data: 要写入的16位数据
 * @retval None
 */
void LCD_WriteData_16Bit(uint16_t data)
{
    LCD_DC_Set();    // 数据模式
    LCD_CS_Clr();    // 片选使能
    
    // 先发送高8位，再发送低8位
    HAL_SPI_Transmit(&hspi1, (uint8_t*)&data + 1, 1, HAL_MAX_DELAY);
    HAL_SPI_Transmit(&hspi1, (uint8_t*)&data, 1, HAL_MAX_DELAY);
    
    LCD_CS_Set();    // 片选禁用
}

void LCD_RESET(void)
{
	LCD_RST_Clr();
	HAL_Delay(50);
	LCD_RST_Set();
	HAL_Delay(50);
}

void LCD_BackLight_On(void){
	HAL_GPIO_WritePin(LCD_LED_GPIO_Port, LCD_LED_Pin, GPIO_PIN_SET);
}

void LCD_BackLight_Off(void){
	HAL_GPIO_WritePin(LCD_LED_GPIO_Port, LCD_LED_Pin, GPIO_PIN_RESET);
}

/**
 * @brief  设置LCD显示窗口
 * @details 设置显示窗口后可以连续发送颜色数据，无需重复设置坐标
 * @param  startX: 窗口起点x轴坐标
 * @param  startY: 窗口起点y轴坐标
 * @param  width:  窗口宽度
 * @param  height: 窗口高度
 * @note   设置显示区域后会自动开启写入模式(RAMWR)
 * @retval None
 */
void LCD_SetWindow(uint16_t startX, uint16_t startY, uint16_t width, uint16_t height)
{
    uint16_t endX = startX + width - 1;
    uint16_t endY = startY + height - 1;
    
    // 设置列地址范围
    LCD_SendCmd(0x2A);        // Column Address Set
    LCD_SendData(startX >> 8);     // 起始列地址高8位
    LCD_SendData(startX & 0xFF);   // 起始列地址低8位
    LCD_SendData(endX >> 8);       // 结束列地址高8位
    LCD_SendData(endX & 0xFF);     // 结束列地址低8位

    // 设置行地址范围
    LCD_SendCmd(0x2B);        // Row Address Set
    LCD_SendData(startY >> 8);     // 起始行地址高8位
    LCD_SendData(startY & 0xFF);   // 起始行地址低8位
    LCD_SendData(endY >> 8);       // 结束行地址高8位
    LCD_SendData(endY & 0xFF);     // 结束行地址低8位
    
    // 开始写入显存
    LCD_SendCmd(0x2C);        // Memory Write
//	LCD_SendCmd(0x2A);
//	LCD_SendData(startX/256);   
//	LCD_SendData(startY%256); 	 
//	LCD_SendData(width/256); 
//	LCD_SendData(width%256);
//	
//	LCD_SendCmd(0x2B);
//	LCD_SendData(startX/256);  
//	LCD_SendData(startY%256);
//	LCD_SendData(height/256); 
//	LCD_SendData(height%256); 	

//	LCD_SendCmd(0x2C);
}

/**
 * @brief  设置LCD光标位置
 * @param  x: x坐标
 * @param  y: y坐标
 * @retval None
 */
void LCD_SetCursor(uint16_t x, uint16_t y)
{
    LCD_SetWindow(x, y, 1, 1);
}

/**
 * @brief  使用指定颜色填充整个屏幕
 * @param  color: 16位RGB565格式的颜色值
 * @note   使用连续写入模式快速填充
 * @retval None
 */
void LCD_Clear(uint16_t color)
{
    uint32_t total_pixels = lcddev.width * lcddev.height;
    uint8_t color_high = color >> 8;
    uint8_t color_low = color & 0xFF;
    
    // 设置全屏显示窗口
    LCD_SetWindow(0, 0, lcddev.width-1, lcddev.height-1);
    
    // 连续发送颜色数据
    LCD_DC_Set();    // 数据模式
    LCD_CS_Clr();    // 片选使能
    
    for(uint32_t i = 0; i < total_pixels; i++) {
        HAL_SPI_Transmit(&hspi1, &color_high, 1, HAL_MAX_DELAY);
        HAL_SPI_Transmit(&hspi1, &color_low, 1, HAL_MAX_DELAY);
    }
    
    LCD_CS_Set();    // 片选禁用
}

/**
 * @brief  设置LCD显示方向
 * @param  direction: 显示方向
 *         0: 0度    (默认竖屏)
 *         1: 90度   (顺时针转90度)
 *         2: 180度  (顺时针转180度)
 *         3: 270度  (顺时针转270度)
 * @note   设置方向的同时会更新LCD设备的宽度和高度参数
 * @retval None
 */
void LCD_SetDirection(uint8_t direction)
{
    // 设置基本的LCD命令
    lcddev.setxcmd = 0x2A;    // 列地址设置命令
    lcddev.setycmd = 0x2B;    // 行地址设置命令
    lcddev.wramcmd = 0x2C;    // 写GRAM命令
    
    switch(direction)
    {
        case 0:     // 0度
            lcddev.width = LCD_WIDTH;
            lcddev.height = LCD_HEIGHT;
            // BGR=1,MY=0,MX=0,MV=0: 正常显示，不翻转，不旋转
            LCD_SendCmd(0x36);
            LCD_SendData((1<<3)|(0<<6)|(0<<7));
            break;
            
        case 1:     // 90度
            lcddev.width = LCD_HEIGHT;
            lcddev.height = LCD_WIDTH;
            // BGR=1,MY=0,MX=1,MV=1: X镜像，行列交换
            LCD_SendCmd(0x36);
            LCD_SendData((1<<3)|(0<<7)|(1<<6)|(1<<5));
            break;
            
        case 2:     // 180度
            lcddev.width = LCD_WIDTH;
            lcddev.height = LCD_HEIGHT;
            // BGR=1,MY=1,MX=1,MV=0: X和Y都镜像
            LCD_SendCmd(0x36);
            LCD_SendData((1<<3)|(1<<6)|(1<<7));
            break;
            
        case 3:     // 270度
            lcddev.width = LCD_HEIGHT;
            lcddev.height = LCD_WIDTH;
            // BGR=1,MY=1,MX=0,MV=1: Y镜像，行列交换
            LCD_SendCmd(0x36);
            LCD_SendData((1<<3)|(1<<7)|(1<<5));
            break;
            
        default:
            break;
    }
}
void LCD_Color_Fill(uint16_t sx,uint16_t sy,uint16_t ex,uint16_t ey,uint16_t *color)
{  
	uint16_t height,width;
	uint16_t i,j;
	width=ex-sx+1; 			//得到填充的宽度
	height=ey-sy+1;			//高度
	
	for(i=0;i<height;i++)
	{
		for(j=0;j<width;j++)
		{
			LCD_SetWindow(sx+j, sy+i,ex, ey);
			LCD_WriteData_16Bit(color[i*width+j]);
		}
	}		  
}
void LCD_Init(void)
{
    // 复位LCD
    LCD_RESET();
    HAL_Delay(100);
 
    // 开始初始化LCD
    LCD_SendCmd(0xCF);
    LCD_SendData(0x00);
    LCD_SendData(0xD9);
    LCD_SendData(0X30);
    
    LCD_SendCmd(0xED);
    LCD_SendData(0x64);
    LCD_SendData(0x03);
    LCD_SendData(0X12);
    LCD_SendData(0X81);
    
    LCD_SendCmd(0xE8);
    LCD_SendData(0x85);
    LCD_SendData(0x10);
    LCD_SendData(0x7A);
    
    LCD_SendCmd(0xCB);
    LCD_SendData(0x39);
    LCD_SendData(0x2C);
    LCD_SendData(0x00);
    LCD_SendData(0x34);
    LCD_SendData(0x02);
    
    LCD_SendCmd(0xF7);
    LCD_SendData(0x20);
    
    LCD_SendCmd(0xEA);
    LCD_SendData(0x00);
    LCD_SendData(0x00);
    
    // Power Control
    LCD_SendCmd(0xC0);
    LCD_SendData(0x1B);
    
    LCD_SendCmd(0xC1);
    LCD_SendData(0x12);
    
    // VCM Control
    LCD_SendCmd(0xC5);
    LCD_SendData(0x08);
    LCD_SendData(0x26);
    
    LCD_SendCmd(0xC7);
    LCD_SendData(0XB7);
    
    // Memory Access Control
    LCD_SendCmd(0x36);
    LCD_SendData(0x08);
    
    LCD_SendCmd(0x3A);
    LCD_SendData(0x55);
    
    LCD_SendCmd(0xB1);
    LCD_SendData(0x00);
    LCD_SendData(0x1A);
    
    // Display Function Control
    LCD_SendCmd(0xB6);
    LCD_SendData(0x0A);
    LCD_SendData(0xA2);
    
    // 3Gamma Function
    LCD_SendCmd(0xF2);
    LCD_SendData(0x00);
    
    LCD_SendCmd(0x26);
    LCD_SendData(0x01);
    
    // Set Gamma
    LCD_SendCmd(0xE0);
    LCD_SendData(0x0F);
    LCD_SendData(0x1D);
    LCD_SendData(0x1A);
    LCD_SendData(0x0A);
    LCD_SendData(0x0D);
    LCD_SendData(0x07);
    LCD_SendData(0x49);
    LCD_SendData(0x66);
    LCD_SendData(0x3B);
    LCD_SendData(0x07);
    LCD_SendData(0x11);
    LCD_SendData(0x01);
    LCD_SendData(0x09);
    LCD_SendData(0x05);
    LCD_SendData(0x04);
    
    LCD_SendCmd(0XE1);
    LCD_SendData(0x00);
    LCD_SendData(0x18);
    LCD_SendData(0x1D);
    LCD_SendData(0x02);
    LCD_SendData(0x0F);
    LCD_SendData(0x04);
    LCD_SendData(0x36);
    LCD_SendData(0x13);
    LCD_SendData(0x4C);
    LCD_SendData(0x07);
    LCD_SendData(0x13);
    LCD_SendData(0x0F);
    LCD_SendData(0x2E);
    LCD_SendData(0x2F);
    LCD_SendData(0x05);
    
    // 设置显示区域
    LCD_SendCmd(0x2B);
    LCD_SendData(0x00);
    LCD_SendData(0x00);
    LCD_SendData(0x01);
    LCD_SendData(0x3F);
    
    LCD_SendCmd(0x2A);
    LCD_SendData(0x00);
    LCD_SendData(0x00);
    LCD_SendData(0x00);
    LCD_SendData(0xEF);
    
    // 退出睡眠模式
    LCD_SendCmd(0x11);
    HAL_Delay(120);
    
    // 开启显示
    LCD_SendCmd(0x29);
    
    // 设置显示方向
    LCD_SetDirection(2);
    
    // 开启背光并清屏
    LCD_BackLight_On();
    LCD_Clear(WHITE);
}


/*************************以下为GUI**********************************************************************************/


/**
 * @brief  在指定位置画点
 * @param  startX: 点的X坐标
 * @param  startY: 点的Y坐标
 * @param  color:  点的颜色(RGB565格式)
 * @note   使用SetWindow函数设置1x1的显示区域后写入颜色数据
 * @retval None
 */
void LCD_DrawPoint(uint16_t startX, uint16_t startY, uint16_t color)
{
	// 设置1x1的显示窗口
	LCD_SetWindow(startX, startY, 1, 1);
	LCD_WriteData_16Bit(color);
}


/*******************************************************************
 * @name       :画线
 * @function   :Draw a line between two points
 * @parameters :	x1:the bebinning x coordinate of the line
				y1:the bebinning y coordinate of the line
				x2:the ending x coordinate of the line
				y2:the ending y coordinate of the line
 * @retvalue   :None
********************************************************************/
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color)
{
	uint16_t t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance; 
	int incx,incy,uRow,uCol; 

	delta_x=x2-x1; //计算坐标增量 
	delta_y=y2-y1; 
	uRow=x1; 
	uCol=y1; 
	if(delta_x>0)incx=1; //设置单步方向 
	else if(delta_x==0)incx=0;//垂直线 
	else {incx=-1;delta_x=-delta_x;} 
	if(delta_y>0)incy=1; 
	else if(delta_y==0)incy=0;//水平线 
	else{incy=-1;delta_y=-delta_y;} 
	if( delta_x>delta_y)distance=delta_x; //选取基本增量坐标轴 
	else distance=delta_y; 
	for(t=0;t<=distance+1;t++ )//画线输出 
	{  
		LCD_DrawPoint(uRow,uCol, color);//画点 
		xerr+=delta_x ; 
		yerr+=delta_y ; 
		if(xerr>distance) 
		{ 
			xerr-=distance; 
			uRow+=incx; 
		} 
		if(yerr>distance) 
		{ 
			yerr-=distance; 
			uCol+=incy; 
		} 
	}  
} 

/**
 * @brief  在指定位置画实心圆
 * @param  centerX: 圆心的X坐标
 * @param  centerY: 圆心的Y坐标
 * @param  radius:  圆的半径
 * @param  color:   圆的颜色(RGB565格式)
 * @retval None
 */
void LCD_DrawFilledCircle(uint16_t centerX, uint16_t centerY, uint16_t radius, uint16_t color)
{
    int16_t x = 0;
    int16_t y = radius;
    int16_t d = 1 - radius;
    int16_t deltaE = 3;
    int16_t deltaSE = -2 * radius + 5;

    // 画初始的八个点
    LCD_DrawLine(centerX - radius, centerY, centerX + radius, centerY, color);

    while (y > x)
    {
        if (d < 0) // 选择东点
        {
            d += deltaE;
            deltaE += 2;
            deltaSE += 2;
        }
        else // 选择东南点
        {
            d += deltaSE;
            deltaE += 2;
            deltaSE += 4;
            y--;
        }
        x++;

        // 画对称的八个点
        LCD_DrawLine(centerX - x, centerY + y, centerX + x, centerY + y, color);
        LCD_DrawLine(centerX - x, centerY - y, centerX + x, centerY - y, color);
        LCD_DrawLine(centerX - y, centerY + x, centerX + y, centerY + x, color);
        LCD_DrawLine(centerX - y, centerY - x, centerX + y, centerY - x, color);
    }
}







//在指定位置显示一个字符,包括部分字符
//x:0~127
//y:0~63
//mode:0,反白显示;1,正常显示				 
//size:选择字体 12/16/24
void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t chr,uint8_t size,uint16_t color,uint16_t bgcolor)
{      			    
	uint8_t temp,t,t1;
	uint8_t y0=y;
	uint8_t csize=(size/8+((size%8)?1:0))*(size/2);		//得到字体一个字符对应点阵集所占的字节数
	chr=chr-' ';//得到偏移后的值		 
    for(t=0;t<csize;t++)
    {   
		if(size==12)temp=font12x12[chr][t]; 	 	//调用1206字体
		else if(size==16)temp=font16x16[chr][t];	//调用1608字体
		else if(size==24)temp=font24x24[chr][t];	//调用2412字体
		else return;								//没有的字库
        for(t1=0;t1<8;t1++)
		{
			if(temp&0x80)LCD_DrawPoint(x,y,color);
			else LCD_DrawPoint(x,y,bgcolor);
			temp<<=1;
			y++;
			if((y-y0)==size)
			{
				y=y0;
				x++;
				break;
			}
		}  	 
    }          
}
void LCD_ShowString(uint16_t x,uint16_t y,const uint8_t *p,uint8_t size,uint16_t color,uint16_t bgcolor)
{	
    while((*p<='~')&&(*p>=' '))//判断是不是非法字符!
    {       
        if(x>(240-(size/2))){x=0;y+=size;}
        if(y>(320-size)){y=x=0;LCD_Clear(WHITE);}
        LCD_ShowChar(x,y,*p,size,color,bgcolor);
        x+=size/2;
        p++;
    }  	
}
void LCD_ShowStringColorful(uint8_t x,uint8_t y,const uint8_t *p,uint8_t size,uint16_t bgcolor)
{	
	uint16_t color;
    while((*p<='~')&&(*p>=' '))//判断是不是非法字符!
    {       
			if(HAL_GetTick()%16==0){color=RED;}
			if(HAL_GetTick()%8==0){color=BLUE;}
			if(HAL_GetTick()%5==0){color=GREEN;}
			if(HAL_GetTick()%16!=0&&HAL_GetTick()%3!=0&&HAL_GetTick()%5!=0){color=YELLOW;}
        if(x>(240-(size/2))){x=0;y+=size;}
        if(y>(320-size)){y=x=0;LCD_Clear(WHITE);}
        LCD_ShowChar(x,y,*p,size,color,bgcolor);
        x+=size/2;
        p++;
    }  	
}
void LCD_ShowPicture(uint16_t x,uint16_t y,uint16_t column,uint16_t row,unsigned short *pic)
{
    uint16_t m,h;
    uint16_t *data=(uint16_t*)pic;
    for(h=0+y;h<row+y;h++) //60
    {
        for(m=0+x;m<column+x;m++) //180
        {
            LCD_DrawPoint(m,h,*data++);
        }
    }
}

//m^n函数
uint32_t oled_pow(uint8_t m,uint8_t n)
{
	uint32_t result=1;	 
	while(n--)result*=m;    
	return result;
}
void LCD_ShowNum(uint8_t x,uint8_t y,uint32_t num,uint8_t len,uint8_t size,uint16_t color,uint16_t bgcolor)
{         	
	uint8_t t,temp;
	uint8_t enshow=0;						   
	for(t=0;t<len;t++)
	{
		temp=(num/oled_pow(10,len-t-1))%10;
		if(enshow==0&&t<(len-1))
		{
			if(temp==0)
			{
				LCD_ShowChar(x+(size/2)*t,y,' ',size,color,bgcolor);
				continue;
			}else enshow=1; 
		 	 
		}
	 LCD_ShowChar(x+(size/2)*t,y,temp+'0',size,color,bgcolor); 
	}
} 