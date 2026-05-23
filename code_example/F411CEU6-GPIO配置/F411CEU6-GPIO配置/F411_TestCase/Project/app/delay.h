#ifndef __DELAY_H
#define __DELAY_H

#include "stm32f4xx.h"

void DelayInit(void);
void DelayUs(uint32_t nus);
void DelayMs(uint32_t nms);

#endif
