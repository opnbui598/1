#include "TASK_PWM.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

extern TIM_HandleTypeDef htim1;

#define SERVO_CHANNEL TIM_CHANNEL_1
static uint32_t angle_to_pulse(uint8_t angle)
{
    if (angle > 180) angle = 180;
    return 500U + (uint32_t)angle * 2000U / 180U;
}

void task_pwm(void *argument)
{
	(void)argument;

	HAL_TIM_PWM_Start(&htim1, SERVO_CHANNEL);

	while(1) {
		uint8_t angle = 90;

		if (g_mode == MODE_MANUAL) {
				angle = g_pot_angle;
		} else if (g_mode == MODE_HOST) {
				angle = g_host_angle;
		}

		__HAL_TIM_SET_COMPARE(
				&htim1,
				SERVO_CHANNEL,
				angle_to_pulse(angle)
		);

		osDelay(20);
	}
}