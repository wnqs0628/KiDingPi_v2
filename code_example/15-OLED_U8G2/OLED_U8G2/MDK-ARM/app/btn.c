#include "btn.h"
#include "gpio.h"


uint8_t btn_scan(){
	uint8_t btnpin;
	if((HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0))==GPIO_PIN_SET)
		{
			HAL_Delay(10);
			while((HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0))==GPIO_PIN_SET);
		btnpin=1;
	}
	if((HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1))==GPIO_PIN_SET)
	{
		HAL_Delay(10);
		while((HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1))==GPIO_PIN_SET);
		btnpin=2;
	}
	

	return btnpin;
}
