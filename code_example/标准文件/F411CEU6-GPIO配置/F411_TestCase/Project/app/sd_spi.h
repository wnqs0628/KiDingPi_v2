#ifndef __SD_SPI_H
#define __SD_SPI_H

#include "stm32f4xx.h"

// SD?????(??)
#define CMD0    0       // GO_IDLE_STATE
#define CMD8    8       // SEND_IF_COND
#define CMD17   17      // READ_SINGLE_BLOCK
#define CMD24   24      // WRITE_BLOCK
#define CMD55   55      // APP_CMD
#define CMD58   58      // READ_OCR
#define ACMD41  41      // SD_SEND_OP_COND (CMD55+CMD41)

// SD?????
#define SD_TYPE_ERR     0x00
#define SD_TYPE_MMC     0x01
#define SD_TYPE_V1      0x02
#define SD_TYPE_V2      0x04
#define SD_TYPE_V2HC    0x06

// ????
#define SD_OK           0x00
#define SD_ERR_TIMEOUT  0x01
#define SD_ERR_CRC      0x02
#define SD_ERR_CMD      0x03
#define SD_ERR_INIT     0x04

// ??????(????????)
#define SD_SPI          SPI1
#define SD_CS_PORT      GPIOA
#define SD_CS_PIN       GPIO_Pin_4
#define SD_SPI_SPEED_LOW   SPI_BaudRatePrescaler_256  // ??????
#define SD_SPI_SPEED_HIGH  SPI_BaudRatePrescaler_4    // ?????

// ????
uint8_t SD_Init(void);
uint8_t SD_ReadSingleBlock(uint8_t *buf, uint32_t sector);
uint8_t SD_WriteSingleBlock(uint8_t *buf, uint32_t sector);
void SD_SPI_SetSpeed(uint16_t prescaler);
uint8_t SD_GetType(void);

// ??SPI??(??sd_spi.c??)
uint8_t SD_ReadWriteByte(uint8_t data);
void SD_CS_Enable(void);
void SD_CS_Disable(void);

#endif
