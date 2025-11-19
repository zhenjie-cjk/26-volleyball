#include "FreeRTOS.h"
#include "task.h"
#include "pitch_task.h"
#include "remote_task.h"
#include "motor_control.h"
#include "cmsis_os2.h"
#include "bsp_rc.h"


GO_t GO_PITCH;

extern osThreadId_t pitch_taskHandle;


void pitch_task(void *argument)
{

//	SemaphoreHandle_t xMutex = xSemaphoreCreateMutex();
	
	while(1)
	{
		if(GO_PITCH.Init_Pos == 0)
		{
			Zero_Torque_Mode (&GO_PITCH,   4);
			GO_Init(&GO_PITCH);
		}
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		switch(pitch_state)
		{
			case PITCH_DOWN:
				Force_Position_Mix_Mode_Absolute(&GO_PITCH,   4,   -5,   6,   GO_PITCH.Init_Pos-0.5f,  0.3,  22);

				break;
			case PITCH_UP:
							//  ½á¹¹Ìå£¬  id£¬  Pos£¬  K_p,  K_w
				Position_Mode(&GO_PITCH,   4,    0.05,  1.5,  0.1);
		
				break;
			case PITCH_MAX:
				
				break;			
		}
		vTaskSuspend(NULL);
	}

}


