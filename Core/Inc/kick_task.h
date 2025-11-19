#ifndef __KICK_TASK_H__
#define __KICK_TASK_H__

#include "motor_control.h"

typedef enum
{
	KICK_ENA = 0,
	KICK_SHOOT_GET_TIME,
	KICK_SHOOT,
	KICK_BACK_GET_TIME,
	KICK_BACK,
	KICK_END
	
}KICK_t;

extern GO_t GO_KICK;
extern KICK_t kick_state;

void kick_task(void *argument);

#endif
