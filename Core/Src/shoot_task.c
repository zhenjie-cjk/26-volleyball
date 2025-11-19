#include "shoot_task.h"
#include "kick_task.h"
#include "remote_task.h"
#include "motor_control.h"
#include "FreeRTOS.h"
#include "task.h" 

/*TEXT_DEFINE*/
//#define SHOOT_TASK_PART1

#define SHOOT_TASK_PART2		//2025.11.17




#define THREE_UP_TIME 150000   //200
#define THREE_DOWN_TIME 500000

#ifdef SHOOT_TASK_PART1
THREE_t three_state;

GO_t GO[3];
uint32_t three_up_time = 0;
uint32_t three_down_time = 0;
uint8_t THREE_STATE = 0;

void shoot_task(void *argument)
{

	while(1)
	{
		if(GO[0].Init_Pos == 0)
		{
			for(uint8_t i=0 ;i<=2 ;i++)
			{	
				Zero_Torque_Mode(&GO[i] , i);
				GO_Init(&GO[i]);//把当前位置记录，作为相对位置初始角度
			}
		}
		if(GO[1].Init_Pos == 0)
		{
			for(uint8_t i=0 ;i<=2 ;i++)
			{
				Zero_Torque_Mode(&GO[i] , i);
				GO_Init(&GO[i]);//把当前位置记录，作为相对位置初始角度
			}
		}
		if(GO[2].Init_Pos == 0)
		{
			for(uint8_t i=0 ;i<=2 ;i++)
			{
				Zero_Torque_Mode(&GO[i] , i);
				GO_Init(&GO[i]);//把当前位置记录，作为相对位置初始角度
			}
		}
		if(GO[0].Init_Pos != 0 && GO[1].Init_Pos != 0 && GO[2].Init_Pos != 0)
		{
			switch(shoot_state)
			{
				case SHOOT_ENA:
					SHOOT_ENA_IMP();
					break;
					
				case SHOOT_EXE:
					SHOOT_EXE_IMP();
					break;
				case SHOOT_MAX:
					
					break;	
			
			
			}
		}
		vTaskDelay(5);
	}
}


void SHOOT_ENA_IMP (void)
{
	three_state = THREE_UP;
			
	/*自动复位*/
	if(GO[0].data.Pos > GO[0].Init_Pos + 0.1f)
	{
		Zero_Torque_Mode(&GO[0],0);
		Zero_Torque_Mode(&GO[1],1);
		Zero_Torque_Mode(&GO[2],2);
					
	}
				
	/*阻尼防晃*/
	else
	{
		Damping_Mode(&GO[0],0,0.1);
		Damping_Mode(&GO[1],1,0.1);
		Damping_Mode(&GO[2],2,0.1);
					
	}


}

void SHOOT_EXE_IMP(void)
{
	/*平台抬起*/
	if(three_state == THREE_UP || three_state == THREE_UP_GET_TIME )
	{
		Position_Mode(&GO[0],   0,    0.65,    4.2,    0.2); //之前位置0.65
		Position_Mode(&GO[1],   1,    0.65,    4.2,    0.2);
		Position_Mode(&GO[2],   2,    0.65,    4.2,    0.2);//平台踮起
				
	}
				
	/*只执行一次，获取开始抬起的时间点*/
	if(three_state == THREE_UP)
	{
		three_up_time = TIM2->CNT;
		three_state = THREE_UP_GET_TIME;
		THREE_STATE = 1;
					
	}
				
	/*平台落下*/
	if ( (TIM2->CNT - three_up_time) >= THREE_UP_TIME && ( three_state == THREE_UP_GET_TIME|| three_state == THREE_DOWN||three_state == THREE_DOWN_GET_TIME)) 
	{
		three_state = THREE_DOWN;
		Position_Mode(&GO[0],   0,    0.1,    1.0,    0.10);
		Position_Mode(&GO[1],   1,    0.1,    1.0,    0.10);
		Position_Mode(&GO[2],   2,    0.1,    1.0,    0.10);//平台落下
				
	}
				
	/*只执行一次，获取开始落下的时间点*/
	if(THREE_STATE == 1 && three_state== THREE_DOWN )
	{
		three_down_time = TIM2->CNT;
		three_state= THREE_DOWN_GET_TIME;
		kick_state = KICK_ENA;
		THREE_STATE = 2;
					
	}
				
	/*零力矩自然下落*/
	if ( (TIM2->CNT - three_down_time) >= THREE_DOWN_TIME &&  (three_state == THREE_DAMP ||three_state== THREE_DOWN) )
	{
		three_state = THREE_DAMP;
		THREE_STATE = 3;
		Zero_Torque_Mode(&GO[0],0);
		Zero_Torque_Mode(&GO[1],1);
		Zero_Torque_Mode(&GO[2],2);
				
	}	
				
	/*阻尼防晃*/
	if ( three_state == THREE_DAMP && GO[0].data.Pos <= GO[0].Init_Pos + 0.1f  )
	{
		Damping_Mode(&GO[0],0,0.1);
		Damping_Mode(&GO[1],1,0.1);
		Damping_Mode(&GO[2],2,0.1);	
		
	}

				
}

#endif

#ifdef SHOOT_TASK_PART2


GO_t GO[3];


void shoot_task(void *argument)
{

	while(1)
	{
		if(GO[0].Init_Pos == 0)
		{
			for(uint8_t i=0 ;i<=2 ;i++)
			{	
				Zero_Torque_Mode(&GO[i] , i);
				GO_Init(&GO[i]);//把当前位置记录，作为相对位置初始角度
			}
		}
		if(GO[1].Init_Pos == 0)
		{
			for(uint8_t i=0 ;i<=2 ;i++)
			{
				Zero_Torque_Mode(&GO[i] , i);
				GO_Init(&GO[i]);//把当前位置记录，作为相对位置初始角度
			}
		}
		if(GO[2].Init_Pos == 0)
		{
			for(uint8_t i=0 ;i<=2 ;i++)
			{
				Zero_Torque_Mode(&GO[i] , i);
				GO_Init(&GO[i]);//把当前位置记录，作为相对位置初始角度
			}
		}
		
		ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
		if(GO[0].Init_Pos != 0 && GO[1].Init_Pos != 0 && GO[2].Init_Pos != 0)
		{
			switch(shoot_state)
			{
				case SHOOT_ENA:
					SHOOT_ENA_IMP();
					break;
					
				case SHOOT_EXE:
					SHOOT_EXE_IMP();
					break;
				case SHOOT_MAX:
					
					break;	
			
			
			}
		}
		vTaskSuspend(NULL);
	}
}


void SHOOT_ENA_IMP (void)
{

			
	/*自动复位*/
	if(GO[0].data.Pos > GO[0].Init_Pos + 0.1f)
	{
		Zero_Torque_Mode(&GO[0],0);
		Zero_Torque_Mode(&GO[1],1);
		Zero_Torque_Mode(&GO[2],2);
		vTaskDelay(20);
		Damping_Mode(&GO[0],0,0.1);
		Damping_Mode(&GO[1],1,0.1);
		Damping_Mode(&GO[2],2,0.1);		
					
	}
				
	/*阻尼防晃*/
	else
	{
		Damping_Mode(&GO[0],0,0.1);
		Damping_Mode(&GO[1],1,0.1);
		Damping_Mode(&GO[2],2,0.1);
					
	}


}

void SHOOT_EXE_IMP(void)
{
	/*平台抬起*/
		Position_Mode(&GO[0],   0,    0.65,    4.2,    0.2); //之前位置0.65
		Position_Mode(&GO[1],   1,    0.65,    4.2,    0.2);
		Position_Mode(&GO[2],   2,    0.65,    4.2,    0.2);//平台踮起
				
		vTaskDelay(250);
			
				
	/*平台落下*/

		Position_Mode(&GO[0],   0,    0.1,    1.0,    0.10);
		Position_Mode(&GO[1],   1,    0.1,    1.0,    0.10);
		Position_Mode(&GO[2],   2,    0.1,    1.0,    0.10);//平台落下
			

		vTaskDelay(500);	
	/*零力矩自然下落*/

		Zero_Torque_Mode(&GO[0],0);
		Zero_Torque_Mode(&GO[1],1);
		Zero_Torque_Mode(&GO[2],2);
				

		vTaskDelay(100);		
	/*阻尼防晃*/

		Damping_Mode(&GO[0],0,0.1);
		Damping_Mode(&GO[1],1,0.1);
		Damping_Mode(&GO[2],2,0.1);	
		
				
}






#endif

