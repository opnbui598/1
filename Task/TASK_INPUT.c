#include "TASK_INPUT.h"
#include "main.h"
#include "adc.h"
#include "cmsis_os.h"

typedef struct {
	GPIO_TypeDef *port;
	uint16_t pin;
	GPIO_PinState last_raw;
	GPIO_PinState stable;
	uint32_t change_tick;
} ButtonState;

static ButtonState key = {
	KEY_GPIO_Port,
	KEY_Pin,
	GPIO_PIN_SET,
	GPIO_PIN_SET,
	0
};

static uint8_t key_pressed_event(uint32_t now)
{
	GPIO_PinState raw = HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin);

	if (raw != key.last_raw) {
		key.last_raw = raw;
		key.change_tick = now;
	}

	if ((now - key.change_tick) >= 20 && raw != key.stable) {
		key.stable = raw;

		if (key.stable == GPIO_PIN_RESET) {
			return 1;
		}
	}

	return 0;
}

void task_input(void *argument)
{
	(void)argument;

	while(1){
		if (HAL_ADC_Start(&hadc1) == HAL_OK) {
			HAL_ADC_PollForConversion(&hadc1, 10);

			uint32_t adc_value = HAL_ADC_GetValue(&hadc1);
			g_pot_angle = (uint8_t)((adc_value * 180U) / 4095U);

			HAL_ADC_Stop(&hadc1);
		}

		if (key_pressed_event(HAL_GetTick())) {
			if (g_mode == MODE_CENTER) {
				g_mode = MODE_MANUAL;
			} else if (g_mode == MODE_MANUAL) {
				g_mode = MODE_HOST;
			} else {
				g_mode = MODE_CENTER;
			}
		}

			osDelay(10);
    }
}