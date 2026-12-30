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

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
volatile ControlMode g_mode = MODE_CENTER;
volatile uint8_t g_pot_angle = 90;
volatile uint8_t g_host_angle = 90;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for TASK_INPUT */
osThreadId_t TASK_INPUTHandle;
const osThreadAttr_t TASK_INPUT_attributes = {
  .name = "TASK_INPUT",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for TASK_PWM */
osThreadId_t TASK_PWMHandle;
const osThreadAttr_t TASK_PWM_attributes = {
  .name = "TASK_PWM",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for TASK_LED */
osThreadId_t TASK_LEDHandle;
const osThreadAttr_t TASK_LED_attributes = {
  .name = "TASK_LED",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for TASK_UART */
osThreadId_t TASK_UARTHandle;
const osThreadAttr_t TASK_UART_attributes = {
  .name = "TASK_UART",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void task_input(void *argument);
void task_pwm(void *argument);
void task_led(void *argument);
void task_uart(void *argument);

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

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of TASK_INPUT */
  TASK_INPUTHandle = osThreadNew(task_input, NULL, &TASK_INPUT_attributes);

  /* creation of TASK_PWM */
  TASK_PWMHandle = osThreadNew(task_pwm, NULL, &TASK_PWM_attributes);

  /* creation of TASK_LED */
  TASK_LEDHandle = osThreadNew(task_led, NULL, &TASK_LED_attributes);

  /* creation of TASK_UART */
  TASK_UARTHandle = osThreadNew(task_uart, NULL, &TASK_UART_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_task_input */
/**
* @brief Function implementing the TASK_INPUT thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_task_input */
__weak void task_input(void *argument)
{
  /* USER CODE BEGIN task_input */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END task_input */
}

/* USER CODE BEGIN Header_task_pwm */
/**
* @brief Function implementing the TASK_PWM thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_task_pwm */
__weak void task_pwm(void *argument)
{
  /* USER CODE BEGIN task_pwm */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END task_pwm */
}

/* USER CODE BEGIN Header_task_led */
/**
* @brief Function implementing the TASK_LED thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_task_led */
__weak void task_led(void *argument)
{
  /* USER CODE BEGIN task_led */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END task_led */
}

/* USER CODE BEGIN Header_task_uart */
/**
* @brief Function implementing the TASK_UART thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_task_uart */
__weak void task_uart(void *argument)
{
  /* USER CODE BEGIN task_uart */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END task_uart */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

