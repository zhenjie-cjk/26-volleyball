#include "remote_task.h"
#include "bsp_rc.h"
#include "FreeRTOS.h"
#include "task.h" 
#include "cmsis_os2.h"

Pitch_t pitch_state = PITCH_MAX;
Shoot_t shoot_state = SHOOT_MAX;

extern osThreadId_t pitch_taskHandle;
extern osThreadId_t shoot_taskHandle;
extern osThreadId_t kick_taskHandle;


//拨杆：左边拨杆sw[0] ，右边拨杆sw[1] 上：1 中3 下：2			
//拨轮：拨到前头是-660	,拨到后头是+660	
static uint8_t last_sw0 = 0xFF;
static uint8_t last_sw1 = 0xFF;

void remote_task(void *argument)
{
	while(1)
	{
		if(rc.sw[0] != last_sw0 )
		{
			last_sw0 = rc.sw[0];
			switch(rc.sw[0])
			{
				case 1:
					pitch_state = PITCH_UP;
					break;
				case 3:
					pitch_state = PITCH_DOWN;
					break;
				case 2:
					pitch_state = PITCH_MAX;
					break;
			
			}
			xTaskNotifyGive(pitch_taskHandle);  /* 通知 pitch_task */
            vTaskResume(pitch_taskHandle);      /* 确保它已就绪 */
		}
		if (last_sw1 != rc.sw[1])
		{
			last_sw1 = rc.sw[1];
			switch(rc.sw[1])
			{
				case 1:
					shoot_state = SHOOT_ENA;
					break;
				case 3:
					shoot_state = SHOOT_EXE;
					break;
				case 2:
					shoot_state = SHOOT_MAX;
					break;
			
			}
			xTaskNotifyGive(shoot_taskHandle);  /* 通知 shoot_task */
			vTaskResume(shoot_taskHandle);      /* 确保它已就绪 */
			xTaskNotifyGive(kick_taskHandle);  /* 通知 kick_task */
			vTaskResume(kick_taskHandle);      /* 确保它已就绪 */
		}
		vTaskDelay(5);
	}
}

