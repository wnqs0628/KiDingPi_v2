#include "touch.h"
#include "ili9341.h"
#include "gpio.h"
#define ERR_RANGE 50 //误差范围 
/****************************************************************************
* 名  称  ：void Touch_Init(void)
* 功  能  ：初始化GPUI管脚
* 入口参数：void
* 出口参数：void
* 说  明  ：void
* 作  者  ：koko
****************************************************************************/
void DelayUs(uint32_t nus)
{
    uint32_t Delay = nus * 168/4;
    do
    {
        __NOP();
    }
    while (Delay --);
}
struct XPT2046_TOUCH xpt2046_touch;
 
/*
函数功能:  初始化
硬件连接:
T_MOSI--PF9
T_MISO--PB2
T_SCK---PB1
T_PEN---PF10
T_CS----PF11
*/

 
 
/*
函数功能:  SPI底层写一个字节
*/
void XPT2046_SPI_WriteOneByte(u8 cmd)
{
    u8 i;
    for(i=0;i<8;i++)
    {
        XPT2046_SCK_reset; //低电平写
        if(cmd&0x80)XPT2046_MOSI_set;//XPT2046_MOSI=1;
        else XPT2046_MOSI_reset;//XPT2046_MOSI=0;
        cmd<<=1;
        XPT2046_SCK_set;//XPT2046_SCK=1; //高电平读,保证数据线稳定
    }
}
 
 
/*
函数功能:  读2个字节
说明: 读取16位数据，最低4位数据无效，有效数据是高12位
*/
u16 XPT2046_ReadData(u8 cmd)
{
    u16 data;
    u8 i;
    XPT2046_CS_reset;//XPT2046_CS=0;  //选中XPT2046
    XPT2046_MOSI_reset;//XPT2046_MOSI=0;
    XPT2046_SCK_reset;//XPT2046_SCK=0;
    XPT2046_SPI_WriteOneByte(cmd);
    
    DelayUs(8); //0.008ms ,等待XPT2046转换完成。
    //消除忙信号
    XPT2046_SCK_reset;//XPT2046_SCK=0;
    DelayUs(1);
    XPT2046_SCK_set;
    
    //连续读取16位的数据
    for(i=0;i<16;i++)
    {
        XPT2046_SCK_reset;//XPT2046_SCK=0; //通知XPT2046,主机需要数据
        XPT2046_SCK_set;//XPT2046_SCK=1; 
        data<<=1;
        if(XPT2046_MISO)data|=0x01;
    }
    data>>=4; //丢弃最低4位
    
    XPT2046_CS_set;//XPT2046_CS=1; //取消选中
    return data;
}
 
/*
XPT2046的命令:
10010000  :测试Y的坐标 0x90
11010000  :测试X的坐标 0xD0
返回值:  0表示没有读取到坐标,1表示读取到当前坐标
//1. 得到左上角和右下角的坐标XY极限值
  x=3831,y=3934
  x=155,y=168
//2. 转换坐标值
  x坐标:3776~316 -->  3460~0
  y坐标:3808~355 -->  3453~0
//3. 计算斜率
  x坐标的斜率: 3460/240=14.4167
  y坐标的斜率: 3453/320=11.6
//4. 得到实际的像素坐标
  x坐标:  320-(模拟量-155)/11.4875
  y坐标:  480-(模拟量-168)/10.79
*/
u8 XPT2046_ReadXY(void)
{
    if(XPT2046_IRQ==0) //判断触摸屏是否按下
    {
        /*1. 得到物理坐标*/
        xpt2046_touch.x0=XPT2046_ReadData(0xD0);
        xpt2046_touch.y0=XPT2046_ReadData(0x90);
      
        /*2. 得到像素坐标*/
        xpt2046_touch.x=240-(xpt2046_touch.x0-316)/14.4167;
        xpt2046_touch.y=320-(xpt2046_touch.y0-355)/10.790625;
        return 1;
    }
    return 0;
}

uint8_t XTP2046_Read_XY2(u16 *x,u16 *y) 
{
	u16 x1,y1;
 	u16 x2,y2;
 	u8 flag;    
    flag=XPT2046_ReadXY(); 
		x1=xpt2046_touch.x;
		y1=xpt2046_touch.y;
    if(flag==0)return(0);
    flag=XPT2046_ReadXY();
		x2=xpt2046_touch.x;
		y2=xpt2046_touch.y;
    if(flag==0)return(0);   
    if(((x2<=x1&&x1<x2+ERR_RANGE)||(x1<=x2&&x2<x1+ERR_RANGE))//前后两次采样在+-50内
    &&((y2<=y1&&y1<y2+ERR_RANGE)||(y1<=y2&&y2<y1+ERR_RANGE)))
    {
        *x=(x1+x2)/2;
        *y=(y1+y2)/2;
        return 1;
    }else return 0;	  
}  