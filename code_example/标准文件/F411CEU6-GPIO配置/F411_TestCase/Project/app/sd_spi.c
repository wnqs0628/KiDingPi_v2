#include "sd_spi.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_spi.h"
#include "stm32f4xx_rcc.h"

static uint8_t SD_Type = SD_TYPE_ERR;

/* ???? */
static uint8_t SD_GetResponse(uint8_t response) {
    uint16_t retry = 0x1FF;
    while((SD_ReadWriteByte(0xFF) != response) && retry--);
    return (retry == 0) ? 0xFF : response;
}

static uint8_t SD_WaitReady(void) {
    uint32_t timeout = 0xFFFF;
    while(timeout-- && (SD_ReadWriteByte(0xFF) != 0xFF));
    return (timeout == 0) ? 1 : 0;
}

/* ?????? */
uint8_t SD_ReadWriteByte(uint8_t data) {
    while(SPI_I2S_GetFlagStatus(SD_SPI, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SD_SPI, data);
    while(SPI_I2S_GetFlagStatus(SD_SPI, SPI_I2S_FLAG_RXNE) == RESET);
    return SPI_I2S_ReceiveData(SD_SPI);
}

void SD_CS_Enable(void) {
    GPIO_ResetBits(SD_CS_PORT, SD_CS_PIN);
    for(uint8_t i=0; i<10; i++) SD_ReadWriteByte(0xFF); // ??CS?????
}

void SD_CS_Disable(void) {
    GPIO_SetBits(SD_CS_PORT, SD_CS_PIN);
    SD_ReadWriteByte(0xFF); // ??8?????
}

uint8_t SD_SendCmd(uint8_t cmd, uint32_t arg, uint8_t crc) {
    uint8_t ret;
    SD_CS_Enable();
    
    SD_ReadWriteByte(cmd | 0x40);
    SD_ReadWriteByte(arg >> 24);
    SD_ReadWriteByte(arg >> 16);
    SD_ReadWriteByte(arg >> 8);
    SD_ReadWriteByte(arg);
    SD_ReadWriteByte(crc | 0x01);
    
    if(cmd == CMD0) SD_ReadWriteByte(0xFF); // ??????
    
    ret = SD_GetResponse(0xFF);
    SD_CS_Disable();
    return ret;
}

uint8_t SD_Init(void) {
    uint16_t retry = 0;
    
    // ?????
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);
    GPIO_InitTypeDef GPIO_InitStruct = {
        .GPIO_Pin = SD_CS_PIN,
        .GPIO_Mode = GPIO_Mode_OUT,
        .GPIO_Speed = GPIO_Speed_50MHz,
        .GPIO_OType = GPIO_OType_PP
    };
    GPIO_Init(SD_CS_PORT, &GPIO_InitStruct);
    SD_CS_Disable();
    
    // ??74+????
    for(uint8_t i=0; i<80; i++) SD_ReadWriteByte(0xFF);
    
    // ??CMD0??
    while((SD_SendCmd(CMD0, 0, 0x95) != 0x01) && (retry++ < 200));
    if(retry >= 200) return SD_ERR_INIT;
    
    // ??SD???
    if(SD_SendCmd(CMD8, 0x1AA, 0x87) == 0x01) {
        for(uint8_t i=0; i<4; i++) SD_ReadWriteByte(0xFF); // ??OCR
        SD_Type = SD_TYPE_V2;
    } else {
        SD_Type = SD_TYPE_V1;
    }
    
    // ?????
    retry = 0;
    while(retry++ < 500) {
        SD_SendCmd(CMD55, 0, 0x65); // ?????CMD55
        if(SD_Type == SD_TYPE_V2) {
            if(SD_SendCmd(ACMD41, 0x40000000, 0x77) == 0x00) break;
        } else {
            if(SD_SendCmd(ACMD41, 0, 0x65) == 0x00) break;
        }
    }
    
    // ??OCR??????
    if(SD_Type == SD_TYPE_V2) {
        SD_SendCmd(CMD58, 0, 0xFD);
        uint32_t ocr = 0;
        for(uint8_t i=0; i<4; i++) ocr = (ocr << 8) | SD_ReadWriteByte(0xFF);
        if(ocr & 0x40000000) SD_Type = SD_TYPE_V2HC;
    }
    
    SD_SPI_SetSpeed(SD_SPI_SPEED_HIGH);
    return SD_OK;
}

uint8_t SD_ReadSingleBlock(uint8_t *buf, uint32_t sector) {
    if(SD_SendCmd(CMD17, (SD_Type==SD_TYPE_V2HC)?sector<<9:sector, 0xFF) != 0x00)
        return SD_ERR_CMD;
    
    while(SD_ReadWriteByte(0xFF) != 0xFE); // ????????
    
    for(uint16_t i=0; i<512; i++) 
        buf[i] = SD_ReadWriteByte(0xFF);
    
    SD_ReadWriteByte(0xFF); // CRC??(??)
    SD_ReadWriteByte(0xFF);
    return SD_OK;
}

uint8_t SD_WriteSingleBlock(uint8_t *buf, uint32_t sector) {
    if(SD_SendCmd(CMD24, (SD_Type==SD_TYPE_V2HC)?sector<<9:sector, 0xFF) != 0x00)
        return SD_ERR_CMD;
    
    SD_ReadWriteByte(0xFF); // ??
    SD_ReadWriteByte(0xFE); // ??????
    
    for(uint16_t i=0; i<512; i++)
        SD_ReadWriteByte(buf[i]);
    
    SD_ReadWriteByte(0xFF); // ?CRC
    SD_ReadWriteByte(0xFF);
    
    if((SD_ReadWriteByte(0xFF) & 0x1F) != 0x05) // ??????
        return SD_ERR_CRC;
    
    while(SD_ReadWriteByte(0xFF) == 0x00); // ??????
    return SD_OK;
}

void SD_SPI_SetSpeed(uint16_t prescaler) {
    SPI_Cmd(SD_SPI, DISABLE);
    SPI_InitTypeDef SPI_InitStruct;
    SPI_StructInit(&SPI_InitStruct);
    SPI_InitStruct.SPI_BaudRatePrescaler = prescaler;
    SPI_Init(SD_SPI, &SPI_InitStruct);
    SPI_Cmd(SD_SPI, ENABLE);
}

uint8_t SD_GetType(void) {
    return SD_Type;
}
