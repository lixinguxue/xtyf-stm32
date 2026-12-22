/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adc.h"
#include "dma.h"
#include "tim.h"
#include "gpio.h"
#include "OLED.h"
#include "stdio.h"
#include "math.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern uint32_t Re_Data;
extern uint8_t LED_Mode;
extern uint8_t ADC_angle;
extern uint8_t USART_a;
extern uint8_t PWM_Speed;
uint32_t re = 0;
uint8_t recieve[3];
uint8_t tar_angle;
uint8_t cur_angle;
uint8_t flag;

/* USER CODE END Variables */
/* Definitions for LED */
osThreadId_t LEDHandle;
const osThreadAttr_t LED_attributes = {
  .name = "LED",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for PWM */
osThreadId_t PWMHandle;
const osThreadAttr_t PWM_attributes = {
  .name = "PWM",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for KEY */
osThreadId_t KEYHandle;
const osThreadAttr_t KEY_attributes = {
  .name = "KEY",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh1,
};
/* Definitions for OLED */
osThreadId_t OLEDHandle;
const osThreadAttr_t OLED_attributes = {
  .name = "OLED",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for USART */
osThreadId_t USARTHandle;
const osThreadAttr_t USART_attributes = {
  .name = "USART",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityRealtime,
};
/* Definitions for USARTQUEUE */
osMessageQueueId_t USARTQUEUEHandle;
const osMessageQueueAttr_t USARTQUEUE_attributes = {
  .name = "USARTQUEUE"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void LED_Free_Start(void *argument);
void PWM_Free_Start(void *argument);
void KEY_Free_Start(void *argument);
void OLED_Free_Start(void *argument);
void USART_Free_Start(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of USARTQUEUE */
  USARTQUEUEHandle = osMessageQueueNew (16, sizeof(uint32_t), &USARTQUEUE_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of LED */
  LEDHandle = osThreadNew(LED_Free_Start, NULL, &LED_attributes);

  /* creation of PWM */
  PWMHandle = osThreadNew(PWM_Free_Start, NULL, &PWM_attributes);

  /* creation of KEY */
  KEYHandle = osThreadNew(KEY_Free_Start, NULL, &KEY_attributes);

  /* creation of OLED */
  OLEDHandle = osThreadNew(OLED_Free_Start, NULL, &OLED_attributes);

  /* creation of USART */
  USARTHandle = osThreadNew(USART_Free_Start, NULL, &USART_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_LED_Free_Start */
/**
  * @brief  Function implementing the LED thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_LED_Free_Start */
void LED_Free_Start(void *argument)
{
  /* USER CODE BEGIN LED_Free_Start */
  /* Infinite loop */
  for(;;)
  {
    if (LED_Mode == 0)
    {
      HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
      osDelay(500);
    }
    else if (LED_Mode == 1)
    {
      HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
      osDelay(200);
    }
    else if (LED_Mode == 2)
    {
      HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
      osDelay(100);
    }
    
    
  }
  /* USER CODE END LED_Free_Start */
}

/* USER CODE BEGIN Header_PWM_Free_Start */
/**
* @brief Function implementing the PWM thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_PWM_Free_Start */
void PWM_Free_Start(void *argument)
{
  /* USER CODE BEGIN PWM_Free_Start */
  /* Infinite loop */
  for(;;)
  {
    if (flag == 0)
    {
      cur_angle = tar_angle;
      __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,(500+2000*cur_angle/180));
    }
    else if (flag == 1)
    {
      if (cur_angle > tar_angle)
      {
      cur_angle = (cur_angle - PWM_Speed) > tar_angle ? (cur_angle - PWM_Speed) : tar_angle;
      }
      else if (cur_angle < tar_angle)
      {
      cur_angle = (cur_angle + PWM_Speed) < tar_angle ? (cur_angle + PWM_Speed) : tar_angle;
      }
      __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,(500+2000*cur_angle/180));
      if (cur_angle == tar_angle)
      {
        flag = 0;
      }
    }
    osDelay(20);
  }
  /* USER CODE END PWM_Free_Start */
}

/* USER CODE BEGIN Header_KEY_Free_Start */
/**
* @brief Function implementing the KEY thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_KEY_Free_Start */
void KEY_Free_Start(void *argument)
{
  /* USER CODE BEGIN KEY_Free_Start */
  /* Infinite loop */
  for(;;)
  {
    HAL_ADC_Start_DMA(&hadc1,&Re_Data,1);
    ADC_angle = Re_Data * 180 / 4095;
    if (LED_Mode == 1)
    {
      tar_angle = ADC_angle;
    }
    else if (LED_Mode == 0)
    {
      tar_angle = 90;
    }
    GPIO_PinState pr,cu;
    pr = HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin);
    osDelay(20);
    cu = HAL_GPIO_ReadPin(KEY_GPIO_Port,KEY_Pin);
    if (pr == GPIO_PIN_SET && cu == GPIO_PIN_RESET)
    {
      LED_Mode++;
      if (LED_Mode == 2)
      {
        __HAL_TIM_CLEAR_FLAG(&htim3,TIM_FLAG_UPDATE);
        HAL_TIM_Base_Start_IT(&htim3);
      }
      else if (LED_Mode == 3)
      {
        LED_Mode = 0;
        HAL_TIM_Base_Stop_IT(&htim3);
      }
      flag = 1;
    }
  }
  /* USER CODE END KEY_Free_Start */
}

/* USER CODE BEGIN Header_OLED_Free_Start */
/**
* @brief Function implementing the OLED thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_OLED_Free_Start */
void OLED_Free_Start(void *argument)
{
  /* USER CODE BEGIN OLED_Free_Start */
  /* Infinite loop */
  for(;;)
  {
    char Mode[16];
    char USART_angle[16];
    char ADC_Angle[16];
    sprintf (Mode , "Mode: %d  ",LED_Mode);
    sprintf(USART_angle,"UART_Angle:%d  ",USART_a);
    sprintf(ADC_Angle,"ADC_Angle:%d  ",ADC_angle);
    OLED_ShowString(1,1,Mode,8);	
    OLED_ShowString(1,17,USART_angle,8);
    OLED_ShowString(1,33,ADC_Angle,8);
    osDelay(1);
  }
  /* USER CODE END OLED_Free_Start */
}

/* USER CODE BEGIN Header_USART_Free_Start */
/**
* @brief Function implementing the USART thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_USART_Free_Start */
void USART_Free_Start(void *argument)
{
  /* USER CODE BEGIN USART_Free_Start */
  /* Infinite loop */
  for(;;)
  {
    
    osMessageQueueGet(USARTQUEUEHandle,&re,NULL,osWaitForever);
    
    recieve[0] = (uint8_t)(re);
    recieve[1] = (uint8_t)(re>>8);
    recieve[2] = (uint8_t)(re>>16);
    if (CRC08_Verify(recieve,3))
    {
      if (recieve[0] == 0xA5)
      {
        USART_a = recieve[1];
        if (LED_Mode == 2)
        {
          tar_angle = USART_a;
        } 
      }
      else if (recieve[0] == 0xFF)
      {
        PWM_Speed = recieve[1];
      }
    }
    osDelay(1);
  }
  /* USER CODE END USART_Free_Start */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

