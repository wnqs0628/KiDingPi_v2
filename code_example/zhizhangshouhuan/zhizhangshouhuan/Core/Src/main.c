/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * if no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "rtc.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"
#include "syswake.h"
#include "algorithm.h"
#include "blood.h"
#include "max30102.h"

#define MENU_ShowTime 0
#define MENU_Menu_SetTime 1
#define MENU_Menu_SetDate 2
#define	MENU_Menu_GetHeart 3

#define MENU_SetTime 10
#define MENU_SetDate 11
#define MENU_GetHeart 12

#define Sethour 0
#define SetMinute 1
#define SetSecond 2

#define SetYear 0
#define SetMonth 1
#define SetDay 2
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
RTC_TimeTypeDef RTCTime;
RTC_DateTypeDef RTCDate;


int MENU;

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
	int setsecond,setminute,sethour,settime;
	int toggle;
	int FlagSetTime=0;
	
	int setyear,setmonth,setday,setdate;
	int FlagSetDate=0;
	
	int GetHeartFlag=0;
	int TrueHeartRate;
	extern int heart;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_RTC_Init();
  /* USER CODE BEGIN 2 */

	
	
	OLED_Init();
	OLED_Clear();
	Max30102_reset();
	MAX30102_Config();
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		if(MENU==MENU_ShowTime){
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
		HAL_RTC_GetTime(&hrtc,&RTCTime,RTC_FORMAT_BIN);
		HAL_RTC_GetDate(&hrtc,&RTCDate,RTC_FORMAT_BIN);
		OLED_ShowNum(20,28,RTCTime.Hours,2,16);
		OLED_ShowNum(50,28,RTCTime.Minutes,2,16);
		OLED_ShowNum(80,28,RTCTime.Seconds,2,16);
		OLED_ShowNum(14,14,20,2,12);
		OLED_ShowNum(26,14,RTCDate.Year,2,12);
		OLED_ShowNum(50,14,RTCDate.Month,2,12);
		OLED_ShowNum(80,14,RTCDate.Date,2,12);
		OLED_Refresh_Gram();
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
				MENU=MENU_Menu_SetTime;
				OLED_Clear();
			}
		}
		if(MENU==MENU_Menu_SetTime){
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
			OLED_ShowString(20,2,"SETTIME",24);
			OLED_ShowString(20,32,"SETDATA",24);
			OLED_DrawRectangle(18,3,105,26,1);
			OLED_Refresh_Gram();
			
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
				OLED_Clear();
				MENU++;
				if(MENU==4){
					MENU=MENU_ShowTime;
				}
			}
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET){
				MENU=MENU_SetTime;
			}
		}
		if(MENU==MENU_Menu_SetDate){
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
			OLED_ShowString(20,2,"SETTIME",24);
			OLED_ShowString(20,32,"SETDATA",24);
			OLED_DrawRectangle(18,36,105,56,1);
			OLED_Refresh_Gram();
			
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
				OLED_Clear();
				MENU++;
				if(MENU==4){
					MENU=MENU_ShowTime;
				}
			}
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET){
				MENU=MENU_SetDate;
			}
		}
		if(MENU==MENU_Menu_GetHeart){
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
			OLED_ShowString(20,2,"GETHEART",24);
			OLED_DrawRectangle(18,2,114,26,1);
			OLED_Refresh_Gram();
			
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
				OLED_Clear();
				MENU++;
				if(MENU==4){
					MENU=MENU_ShowTime;
				}
			}
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET){
				MENU=MENU_GetHeart;
			}
		}
		if(MENU==MENU_SetTime){
			
			
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET);
			OLED_ShowNum(20,28,sethour,2,16);
			OLED_ShowNum(50,28,setminute,2,16);
			OLED_ShowNum(80,28,setsecond,2,16);
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET){
				while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET);
				settime++;
				FlagSetTime=0;
				if(settime==3){
					RTCTime.Hours=sethour;
					RTCTime.Minutes=setminute;
					RTCTime.Seconds=setsecond;
					HAL_RTC_SetTime(&hrtc,&RTCTime,RTC_FORMAT_BIN);
					MENU=MENU_ShowTime;
				}
			}
			if(settime==Sethour){
				if(FlagSetTime==0){
				HAL_RTC_GetTime(&hrtc,&RTCTime,RTC_FORMAT_BIN);
				HAL_RTC_GetDate(&hrtc,&RTCDate,RTC_FORMAT_BIN);
					sethour=RTCTime.Hours;
					setminute=RTCTime.Minutes;
					setsecond=RTCTime.Seconds;
			OLED_ShowString(5,50,"sethour",16);
			OLED_ShowNum(20,28,sethour,2,16);
			OLED_ShowNum(50,28,setminute,2,16);
			OLED_ShowNum(80,28,setsecond,2,16);
				OLED_Refresh_Gram();
					FlagSetTime=1;
				}
				if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
					while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
					sethour++;
					OLED_ShowNum(20,28,sethour,2,16);
					OLED_ShowNum(50,28,setminute,2,16);
					OLED_ShowNum(80,28,setsecond,2,16);
					OLED_Refresh_Gram();
					if(sethour>=24){
						sethour=0;
					}
				}
			}
			if(settime==SetMinute){
				if(FlagSetTime==0){
			OLED_ShowString(5,50,"setminute",16);
			OLED_ShowNum(20,28,sethour,2,16);
			OLED_ShowNum(50,28,setminute,2,16);
			OLED_ShowNum(80,28,setsecond,2,16);
				OLED_Refresh_Gram();
					FlagSetTime=1;
				}
				if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
					while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
					setminute++;
					OLED_ShowNum(20,28,sethour,2,16);
					OLED_ShowNum(50,28,setminute,2,16);
					OLED_ShowNum(80,28,setsecond,2,16);
					OLED_Refresh_Gram();
					if(setminute>=59){
						setminute=-1;
					}
				}
			}
			if(settime==SetSecond){
				if(FlagSetTime==0){
			OLED_ShowString(5,50,"setsecond",16);
			OLED_ShowNum(20,28,sethour,2,16);
			OLED_ShowNum(50,28,setminute,2,16);
			OLED_ShowNum(80,28,setsecond,2,16);
				OLED_Refresh_Gram();
					FlagSetTime=1;
				}
				if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
					while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
					setsecond++;
					OLED_ShowNum(20,28,sethour,2,16);
					OLED_ShowNum(50,28,setminute,2,16);
					OLED_ShowNum(80,28,setsecond,2,16);
					OLED_Refresh_Gram();
					if(setsecond>=59){
						setsecond=-1;
					}
				}
			}
			
			
		}
		if(MENU==MENU_SetDate){

				
			
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET);
			
			OLED_ShowNum(20,14,setyear,2,12);
			OLED_ShowNum(50,14,setmonth,2,12);
			OLED_ShowNum(80,14,setday,2,12);
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET){
				while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET);
				setdate++;
				FlagSetDate=0;
				if(setdate==3){
					RTCDate.Year=setyear;
					RTCDate.Month=setmonth;
					RTCDate.Date=setday;
					HAL_RTC_SetDate(&hrtc,&RTCDate,RTC_FORMAT_BIN);
					MENU=MENU_ShowTime;
				}
			}
			if(setdate==Sethour){
				if(FlagSetDate==0){
					OLED_Clear();
				HAL_RTC_GetTime(&hrtc,&RTCTime,RTC_FORMAT_BIN);
				HAL_RTC_GetDate(&hrtc,&RTCDate,RTC_FORMAT_BIN);
					setyear=RTCDate.Year;
					setmonth=RTCDate.Month;
					setday=RTCDate.Date;
			OLED_ShowString(5,50,"setyear",12);
			OLED_ShowNum(20,14,setyear,2,12);
			OLED_ShowNum(50,14,setmonth,2,12);
			OLED_ShowNum(80,14,setday,2,12);
				OLED_Refresh_Gram();
					FlagSetDate=1;
				}
				if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
					while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
					setyear++;
					OLED_ShowNum(20,14,setyear,2,12);
					OLED_ShowNum(50,14,setmonth,2,12);
					OLED_ShowNum(80,14,setday,2,12);
					OLED_Refresh_Gram();
					if(setyear>=99){
						setyear=0;
					}
				}
			}
			if(setdate==SetMonth){
				if(FlagSetDate==0){
			OLED_ShowString(5,50,"setmonth",16);
			OLED_ShowNum(20,14,setyear,2,12);
			OLED_ShowNum(50,14,setmonth,2,12);
			OLED_ShowNum(80,14,setday,2,12);
				OLED_Refresh_Gram();
					FlagSetDate=1;
				}
				if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
					while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
					setmonth++;
					OLED_ShowNum(20,14,setyear,2,12);
					OLED_ShowNum(50,14,setmonth,2,12);
					OLED_ShowNum(80,14,setday,2,12);
					OLED_Refresh_Gram();
					if(setmonth>=12){
						setmonth=-1;
					}
				}
			}
			if(setdate==SetDay){
				if(FlagSetDate==0){
			OLED_ShowString(5,50,"setdate",16);
					OLED_ShowNum(20,14,setyear,2,12);
					OLED_ShowNum(50,14,setmonth,2,12);
					OLED_ShowNum(80,14,setday,2,12);
				OLED_Refresh_Gram();
					FlagSetDate=1;
				}
				if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
					while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET);
					setday++;
					OLED_ShowNum(20,14,setyear,2,12);
					OLED_ShowNum(50,14,setmonth,2,12);
					OLED_ShowNum(80,14,setday,2,12);
					OLED_Refresh_Gram();
					if(setday>=31){
						setday=-1;
					}
				}
			}
			
			
		}
		if(MENU==MENU_GetHeart){
			while(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET);
			if(GetHeartFlag==0){
				OLED_Clear();
				
				OLED_ShowString(0,20,"Heart Getting...",16);
			OLED_Refresh_Gram();
			blood_Loop();
				TrueHeartRate=heart;
				
				GetHeartFlag=1;
				}
			if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_SET){
				MENU=MENU_ShowTime;
				}
		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)==GPIO_PIN_SET){
				GetHeartFlag=0;
				}
			}
		if(HAL_GetTick()>9000 && MENU==MENU_ShowTime){
			
			OLED_Clear();
			EnterSleepMode();
		}
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 12;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
