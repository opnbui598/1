/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "CRCs.h"
#include <string.h>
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

/* USER CODE BEGIN PV */

static uint8_t uart_rx_byte;
static uint8_t input_lines[2][33];

static volatile uint8_t input_len[2] = {0, 0};
static volatile uint8_t completed_lines = 0;
static volatile uint8_t pair_ready = 0;
static volatile uint8_t input_invalid = 0;    
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static uint8_t IsEnglishLetter(uint8_t ch);
static uint8_t FindLongestCommonSubstring(
    const uint8_t *line1, uint8_t len1,
    const uint8_t *line2, uint8_t len2,
    uint8_t *start_in_line1);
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
  MX_DMA_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	if (HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1) != HAL_OK)
{
    Error_Handler();
}
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
    if (pair_ready)
    {
        uint8_t lines[2][33];
        uint8_t lengths[2];
        uint8_t invalid;
        uint32_t primask = __get_PRIMASK();
        __disable_irq();

        memcpy(lines, input_lines, sizeof(lines));
        lengths[0] = input_len[0];
        lengths[1] = input_len[1];
        invalid = input_invalid;

        input_len[0] = 0;
        input_len[1] = 0;
        completed_lines = 0;
        pair_ready = 0;
        input_invalid = 0;

        memset(input_lines, 0, sizeof(input_lines));

        __set_PRIMASK(primask);

        if (invalid)
        {
            const uint8_t msg[] = "ERR: INPUT\r\n";
            HAL_UART_Transmit(&huart1, (uint8_t *)msg,
                              sizeof(msg) - 1, 100);
        }
        else
        {
            uint8_t start = 0;
            uint8_t common_len = FindLongestCommonSubstring(
                lines[0], lengths[0],
                lines[1], lengths[1],
                &start);

            if (common_len == 0)
            {
                const uint8_t msg[] = "NONE\r\n";
                HAL_UART_Transmit(&huart1, (uint8_t *)msg,
                                  sizeof(msg) - 1, 100);
            }
            else
            {
                uint8_t reply[34];

                memcpy(reply, &lines[0][start], common_len);
                reply[common_len] = '\r';
                reply[common_len + 1] = '\n';

                HAL_UART_Transmit(&huart1, reply,
                                  common_len + 2, 100);
            }
        }
    }
}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

static uint8_t IsEnglishLetter(uint8_t ch)
{
    return ((ch >= 'A' && ch <= 'Z') ||
            (ch >= 'a' && ch <= 'z'));
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        uint8_t ch = uart_rx_byte;

        if (!pair_ready)
        {
            if (ch == '\r')
            {
            }
            else if (ch == '\n')
            {
                input_lines[completed_lines][input_len[completed_lines]] = '\0';
                completed_lines++;

                if (completed_lines >= 2)
                {
                    pair_ready = 1;
                }
            }
            else if (!IsEnglishLetter(ch))
            {
                input_invalid = 1;
            }
            else if (input_len[completed_lines] < 32)
            {
                input_lines[completed_lines][input_len[completed_lines]] = ch;
                input_len[completed_lines]++;
                input_lines[completed_lines][input_len[completed_lines]] = '\0';
            }
            else
            {
                input_invalid = 1;
            }
        }
        if (HAL_UART_Receive_IT(huart, &uart_rx_byte, 1) != HAL_OK)
        {
            Error_Handler();
        }
    }
}

static uint8_t FindLongestCommonSubstring(
    const uint8_t *line1, uint8_t len1,
    const uint8_t *line2, uint8_t len2,
    uint8_t *start_in_line1)
{
    uint8_t best_len = 0;
    uint8_t best_start = 0;
    for (uint8_t i = 0; i < len1; i++)
    {
        for (uint8_t j = 0; j < len2; j++)
        {
            uint8_t match_len = 0;

            while ((i + match_len < len1) &&
                   (j + match_len < len2) &&
                   (line1[i + match_len] == line2[j + match_len]))
            {
                match_len++;
            }

            if (match_len > best_len)
            {
                best_len = match_len;
                best_start = i;
            }
        }
    }

    *start_in_line1 = best_start;
    return best_len;
}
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
