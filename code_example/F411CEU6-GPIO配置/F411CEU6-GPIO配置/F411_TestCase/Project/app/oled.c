#include "oled.h"
#include "font.h"  // ????

// ????
void OLED_WriteCmd(uint8_t cmd) {
    uint8_t buf[2] = {OLED_CMD, cmd};
    while(I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));
    I2C_GenerateSTART(I2C1, ENABLE);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));
    
    I2C_Send7bitAddress(I2C1, OLED_ADDRESS, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
    
    I2C_SendData(I2C1, buf[0]);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    
    I2C_SendData(I2C1, buf[1]);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    
    I2C_GenerateSTOP(I2C1, ENABLE);
}

// ????
void OLED_WriteData(uint8_t data) {
    uint8_t buf[2] = {OLED_DATA, data};
    while(I2C_GetFlagStatus(I2C1, I2C_FLAG_BUSY));
    I2C_GenerateSTART(I2C1, ENABLE);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT));
    
    I2C_Send7bitAddress(I2C1, OLED_ADDRESS, I2C_Direction_Transmitter);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));
    
    I2C_SendData(I2C1, buf[0]);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    
    I2C_SendData(I2C1, buf[1]);
    while(!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTED));
    
    I2C_GenerateSTOP(I2C1, ENABLE);
}

// ???OLED
void OLED_Init(void) {
    DelayMs(100);
    OLED_WriteCmd(0xAE); // ????
    
    OLED_WriteCmd(0xD5); // ????????
    OLED_WriteCmd(0x80);
    
    OLED_WriteCmd(0xA8); // ??????
    OLED_WriteCmd(0x3F);
    
    OLED_WriteCmd(0xD3); // ??????
    OLED_WriteCmd(0x00);
    
    OLED_WriteCmd(0x40); // ?????
    
    OLED_WriteCmd(0x8D); // ?????
    OLED_WriteCmd(0x14);
    
    OLED_WriteCmd(0x20); // ????????
    OLED_WriteCmd(0x02); // ?????
    
    OLED_WriteCmd(0xA1); // ????
    OLED_WriteCmd(0xC8); // ????
    
    OLED_WriteCmd(0xDA); // ??COM????
    OLED_WriteCmd(0x12);
    
    OLED_WriteCmd(0x81); // ?????
    OLED_WriteCmd(0xCF);
    
    OLED_WriteCmd(0xD9); // ???????
    OLED_WriteCmd(0xF1);
    
    OLED_WriteCmd(0xDB); // ??VCOMH
    OLED_WriteCmd(0x30);
    
    OLED_WriteCmd(0xA4); // ??????
    OLED_WriteCmd(0xA6); // ??????
    
    OLED_WriteCmd(0xAF); // ????
    
    OLED_Clear();
    OLED_SetPos(0, 0);
}

// ??
void OLED_Clear(void) {
    uint8_t i, j;
    for (i = 0; i < 8; i++) {
        OLED_WriteCmd(0xB0 + i);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        for (j = 0; j < 128; j++) {
            OLED_WriteData(0x00);
        }
    }
}

// ????
void OLED_DisplayOn(void) {
    OLED_WriteCmd(0x8D);
    OLED_WriteCmd(0x14);
    OLED_WriteCmd(0xAF);
}

// ????
void OLED_DisplayOff(void) {
    OLED_WriteCmd(0x8D);
    OLED_WriteCmd(0x10);
    OLED_WriteCmd(0xAE);
}

// ??????
void OLED_SetPos(uint8_t x, uint8_t y) {
    OLED_WriteCmd(0xB0 + y);
    OLED_WriteCmd(((x & 0xF0) >> 4) | 0x10);
    OLED_WriteCmd((x & 0x0F) | 0x00);
}

// ??????
void OLED_ShowChar(uint8_t x, uint8_t y, char chr) {
    uint8_t c = chr - ' ';
    if (x > 120) {
        x = 0;
        y++;
    }
    OLED_SetPos(x, y);
    for (uint8_t i = 0; i < 6; i++) {
        OLED_WriteData(Font6x8[c][i]);
    }
}

// ?????
void OLED_ShowString(uint8_t x, uint8_t y, char *str) {
    while (*str != '\0') {
        OLED_ShowChar(x, y, *str++);
        x += 6;
        if (x > 120) {
            x = 0;
            y++;
        }
    }
}

// ????
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len) {
    char str[10];
    sprintf(str, "%d", num);
    OLED_ShowString(x, y, str);
}

// ?????
void OLED_ShowFloat(uint8_t x, uint8_t y, float num, uint8_t prec) {
    char str[20];
    sprintf(str, "%.*f", prec, num);
    OLED_ShowString(x, y, str);
}
