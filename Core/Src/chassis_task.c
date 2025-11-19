#include "chassis_task.h"
#include "can.h"
#include "pid.h"
#include "vofa.h"
#include "usart.h"
#include "bsp_rc.h"
#include "resolution.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "task.h" 

#ifdef THREE_WHEEL
void chassis_task(void *argument)
{
	calculate_Init();
	
	while(1)
	{
		calculate_go();
		vTaskDelay(10);
	}
	
}

#endif

#ifdef FOUR_WHEEL

void chassis_task(void *argument)
{
	while(1)
	{
		omni_x_ik(&wheel_rc[4]); //解算各轮速度	
		for (int i = 0; i < 4;i++) 
		{
			target_spd[i]=mmps_to_rpm(wheel_rc[i])*40;
		}
		for (int i = 0; i < 4;i++)
		{
			gCurrent[i] = (int16_t)speed_loop_ctrl(&pid_spd[i], target_spd[i], moto_chassis[i].rpm);

		}
		CAN_DJI_TX();
		vTaskDelay(10);
	}
	
}


#endif

