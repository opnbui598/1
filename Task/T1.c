#include "T1.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

extern osThreadId_t T1Handle;
void t1(void *argument){
	while (1){
		vTaskDelay(1);
	}
}