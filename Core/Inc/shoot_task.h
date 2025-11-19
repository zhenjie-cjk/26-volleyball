#ifndef __SHOOT_TASK_H__
#define __SHOOT_TASK_H__

#include "motor_control.h"

typedef enum
{
	THREE_UP = 0,
	THREE_UP_GET_TIME,
	THREE_DOWN,
	THREE_DOWN_GET_TIME,
	THREE_DAMP
}THREE_t;

extern THREE_t three_state;
extern GO_t GO[3];

void shoot_task(void *argument);
void SHOOT_ENA_IMP (void);
void SHOOT_EXE_IMP(void);

#endif
