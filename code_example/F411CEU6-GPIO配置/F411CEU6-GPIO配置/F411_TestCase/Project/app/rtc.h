#ifndef __RTC_H
#define __RTC_H

#include "stm32f4xx.h"
#define RTC_BACKUP_REG RTC_BKP_DR0
#define INIT_MAGIC_NUM 0xA5A5

// ?????(????????)
//#define RTC_CLOCK_SOURCE_LSE  // ??32.768KHz??
#define RTC_CLOCK_SOURCE_LSI    // ????RC???

typedef struct {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t weekday;  // 1=Monday...7=Sunday
    uint8_t day;
    uint8_t month;
    uint16_t year;
} RTC_DateTime;

// ?????(??????)
ErrorStatus RTC_Config(void);

// ??????
void RTC_SetDateTime(RTC_DateTime *dt);
void RTC_GetDateTime(RTC_DateTime *dt);

#endif
