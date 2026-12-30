#include "TASK_LED.h"
#include "main.h"
#include "cmsis_os.h"

void task_led(void *argument)
{
	(void)argument;

	while(1) {
		if (g_mode == MODE_CENTER) {
			HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
			osDelay(500);
		} else if (g_mode == MODE_MANUAL) {
			HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
			osDelay(10);
		} else {
			HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
			osDelay(100);
			}
	}
}