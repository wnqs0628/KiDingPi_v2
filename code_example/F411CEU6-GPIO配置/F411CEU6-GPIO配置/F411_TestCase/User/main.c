#include "stm32f4xx.h"
#include "oled.h"
#include "delay.h"
#include "rtc.h"
void RCC_Configuration(void);
void GPIO_Configuration(void);
void I2C_Configuration(void);

int main(void) {
    RCC_Configuration();
    GPIO_Configuration();
    I2C_Configuration();
    
    DelayInit();
    OLED_Init();
    OLED_Clear();
		if(RTC_Config() != SUCCESS) {
        while(1); // ?????
    }
		
    RTC_DateTime defaultTime = {
        .year = 2025,
        .month = 4,
        .day = 26,
        .weekday = 6, // ??
        .hour = 12,
        .minute = 0,
        .second = 0
    };
    RTC_SetDateTime(&defaultTime);
       

    

    
    while (1) {
			OLED_Clear();
		  RTC_DateTime current;
      RTC_GetDateTime(&current);
			OLED_ShowNum(5,30,current.hour,2);
			OLED_ShowString(15,30,":");
			OLED_ShowNum(25,30,current.minute,2);
			OLED_ShowString(35,30,":");
			OLED_ShowNum(45,30,current.second,2);
      DelayMs(1200);
    }
}

void RCC_Configuration(void) {
    RCC_DeInit();
    
    RCC_HSEConfig(RCC_HSE_ON);
    while(RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET);
    
    RCC_PLLConfig(RCC_PLLSource_HSE, 8, 84, 2, 7);
    RCC_PLLCmd(ENABLE);
    while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET);
    
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
    while(RCC_GetSYSCLKSource() != 0x08);
    
    RCC_HCLKConfig(RCC_SYSCLK_Div1);
    RCC_PCLK1Config(RCC_HCLK_Div2);
    RCC_PCLK2Config(RCC_HCLK_Div1);
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
}

void GPIO_Configuration(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // I2C1 SCL and SDA
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource6, GPIO_AF_I2C1);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource7, GPIO_AF_I2C1);
}

void I2C_Configuration(void) {
    I2C_InitTypeDef I2C_InitStructure;
    
    I2C_DeInit(I2C1);
    
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed = 400000;
    
    I2C_Init(I2C1, &I2C_InitStructure);
    I2C_Cmd(I2C1, ENABLE);
}
