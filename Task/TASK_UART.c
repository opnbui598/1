#include "TASK_UART.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "usart.h"
#include "queue.h"
#include "CRCs.h"

static QueueHandle_t uart_rx_queue;
static uint8_t uart_rx_byte;

void task_uart_init(void)
{
    uart_rx_queue = xQueueCreate(32, sizeof(uint8_t));
}

void task_uart(void *argument)
{
	(void)argument;

	uint8_t byte;
	uint8_t frame[3];
	uint8_t index = 0;
	task_uart_init();
	HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1);

	for (;;) {
		if (xQueueReceive(uart_rx_queue, &byte, portMAX_DELAY) == pdPASS) {
			if (index == 0) {
				if (byte == 0xA5) {
						frame[index++] = byte;
				}
			} else {
				frame[index++] = byte;

				if (index == 3) {
					index = 0;

					if (frame[1] <= 180 && CRC08_Verify(frame, 3)) {
						g_host_angle = frame[1];

						CRC08_Append(frame, 3);
						HAL_UART_Transmit(&huart1, frame, 3, HAL_MAX_DELAY);
						}
				}
			}
		}
	}
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart->Instance == USART1) {
		BaseType_t higher_priority_task_woken = pdFALSE;

		xQueueSendFromISR(
			uart_rx_queue,
			&uart_rx_byte,
			&higher_priority_task_woken
		);

			HAL_UART_Receive_IT(&huart1, &uart_rx_byte, 1);

			portYIELD_FROM_ISR(higher_priority_task_woken);
	}
}