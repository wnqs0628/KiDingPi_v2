#include "rtc.h"
#include "stm32f4xx_pwr.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_rtc.h"

#define RTC_BACKUP_REG    RTC_BKP_DR0
#define INIT_MAGIC_NUM    0xA5A5

// BCD????
static uint8_t DEC2BCD(uint8_t num) {
    return ((num/10)<<4) | (num%10);
}

static uint8_t BCD2DEC(uint8_t num) {
    return ((num>>4)*10) + (num&0x0F);
}

ErrorStatus RTC_Config(void) {
    ErrorStatus status = ERROR;
    
    // 1. ??PWR?BKP??
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    PWR_BackupAccessCmd(ENABLE);
    
    // 2. ?????
#if defined(RTC_CLOCK_SOURCE_LSE)
    RCC_LSEConfig(RCC_LSE_ON);
    while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET);
    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
#else
    RCC_LSICmd(ENABLE);
    while(RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET);
    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
#endif
    
    // 3. ??RTC??
    RCC_RTCCLKCmd(ENABLE);
    
    // 4. ????
    RTC_WaitForSynchro();
    
    // 5. ??????????
    RTC_InitTypeDef rtc;
    rtc.RTC_HourFormat = RTC_HourFormat_24;
    rtc.RTC_AsynchPrediv = 0x7F;   // LSE:32768/(127+1)=256Hz
    rtc.RTC_SynchPrediv = 0xFF;    // 256Hz/(255+1)=1Hz
    status = RTC_Init(&rtc);
    
    // 6. ???????
    if(status == SUCCESS) {
        RTC_WriteBackupRegister(RTC_BACKUP_REG, INIT_MAGIC_NUM);
    }
    
    return status;
}

void RTC_SetDateTime(RTC_DateTime *dt) {
    RTC_TimeTypeDef time;
    RTC_DateTypeDef date;
    
    time.RTC_H12 = RTC_H12_AM;
    time.RTC_Hours = DEC2BCD(dt->hour);
    time.RTC_Minutes = DEC2BCD(dt->minute);
    time.RTC_Seconds = DEC2BCD(dt->second);
    
    date.RTC_Date = DEC2BCD(dt->day);
    date.RTC_Month = DEC2BCD(dt->month);
    date.RTC_Year = DEC2BCD(dt->year % 100);
    date.RTC_WeekDay = dt->weekday;
    
    RTC_SetTime(RTC_Format_BIN, &time);
    RTC_SetDate(RTC_Format_BIN, &date);
}

void RTC_GetDateTime(RTC_DateTime *dt) {
    RTC_TimeTypeDef time;
    RTC_DateTypeDef date;
    
    RTC_GetTime(RTC_Format_BIN, &time);
    RTC_GetDate(RTC_Format_BIN, &date);
    
    dt->hour = BCD2DEC(time.RTC_Hours);
    dt->minute = BCD2DEC(time.RTC_Minutes);
    dt->second = BCD2DEC(time.RTC_Seconds);
    dt->weekday = date.RTC_WeekDay;
    dt->day = BCD2DEC(date.RTC_Date);
    dt->month = BCD2DEC(date.RTC_Month);
    dt->year = BCD2DEC(date.RTC_Year) + 2000;
}
