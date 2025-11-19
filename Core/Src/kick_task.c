#include "kick_task.h"
#include "remote_task.h"
#include "motor_control.h"
#include "FreeRTOS.h"
#include "task.h"
#include "tim.h"

GO_t GO_KICK;

/*TEXT_DEFINE*/
//#define KICK_TASK_PART1		//外部定时器时钟计时
#define KICK_TASK_PART2		//RTOS时钟

#ifdef KICK_TASK_PART1

#define KICK_SHOOT_TIME 295000   //295
#define KICK_BACK_TIME 200000

#define KICK_SHOOT_STATE_Relative -0.61 //35度

KICK_t kick_state;
uint32_t kick_shoot_time;
uint32_t kick_back_time;




void kick_task(void *argument)
{
	while(1)
	{
		if(GO_KICK.Init_Pos == 0)
		{
			Zero_Torque_Mode(&GO_KICK, 3);
			GO_Init(&GO_KICK);//把当前位置记录，作为相对位置初始角度
		}
		switch(shoot_state)
		{
			case SHOOT_ENA:
				Position_Mode(&GO_KICK ,3 ,3.1 ,2 ,0.1);//3.1
				break;
				
			case SHOOT_EXE:
				switch (kick_state) 
				{
					case KICK_ENA:
						kick_shoot_time = TIM2->CNT;
						kick_state      = KICK_SHOOT;
						break;
					
					case KICK_SHOOT:
						if ((TIM2->CNT - kick_shoot_time) >= KICK_SHOOT_TIME)
						{
//							Position_Mode(&GO_KICK, 3, -1.5f, 4.5f, 0.1f);
							Force_Position_Mix_Mode_Relative(&GO_KICK, 3, -0.3 ,0.01 ,-0.61 ,0.00 ,0);//35度
							kick_back_time = TIM2->CNT;
							kick_state = KICK_BACK;         
						}
						break;
						
					case KICK_BACK:
//						if ((TIM2->CNT - kick_back_time) >= KICK_BACK_TIME)
						if (GO_KICK.data.Pos <= GO_KICK.Init_Pos + KICK_SHOOT_STATE_Relative)
						{
							Position_Mode(&GO_KICK, 3 , 3.1f , 0.8f , 0.1f );
							kick_state = KICK_BACK;          
						}
						break;

					default:                                  
						break;
				}

		
				break;
			case SHOOT_MAX:
				
				break;			
		}
		
	
		vTaskDelay(5);
	}



}

#endif

#ifdef KICK_TASK_PART2

void kick_task(void *argument)
{
	while(1)
	{
		if(GO_KICK.Init_Pos == 0)
		{
			Zero_Torque_Mode(&GO_KICK, 3);
			GO_Init(&GO_KICK);//把当前位置记录，作为相对位置初始角度
		}
		ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
		switch(shoot_state)
		{
			case SHOOT_ENA:
				Position_Mode(&GO_KICK ,3 ,3.1 ,2 ,0.1);//3.1
				break;
				
			case SHOOT_EXE:
				vTaskDelay(295);
				Force_Position_Mix_Mode_Relative(&GO_KICK, 3, 0 ,4.0 ,-0.61 ,0.15 ,4);//35度
				
//				Position_Mode(&GO_KICK, 3 , 3.1f , 0.8f , 0.1f );
				break;
			case SHOOT_MAX:
				break;			
		}
		
	
		vTaskSuspend(NULL);
	}



}









#endif



