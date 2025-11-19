#ifndef __REMOTE_TASK_H__
#define __REMOTE_TASK_H__
#include "stm32f4xx.h"                  // Device header

//»÷Çò
typedef enum 
{
	PITCH_UP = 0,
	PITCH_DOWN,
	PITCH_MAX
}Pitch_t;

typedef enum 
{
	SHOOT_ENA = 0,
	SHOOT_EXE,
	SHOOT_MAX
}Shoot_t;

extern Pitch_t pitch_state;
extern Shoot_t shoot_state;

void remote_task(void *argument);


#endif
