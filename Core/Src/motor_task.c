#include "motor_task.h"
#include "shoot_task.h"
#include "pitch_task.h"
#include "kick_task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "motor_control.h"

void motor_task(void *argument)
{
	while(1)
	{	
		for(uint8_t i = 0 ;i <= 2 ;i++)
		{
			SEND_PID(&GO[i]);
		}
		SEND_PID(&GO_PITCH );
		SEND_PID(&GO_KICK );
	
		vTaskDelay(5);
	}




}








