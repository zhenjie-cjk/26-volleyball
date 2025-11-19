#include "text.h"
#include "motor_control.h"
GO_t GO_text[4];
void text_GO(void)
{
	Zero_Torque_Mode(&GO_text[0],0);
	Zero_Torque_Mode(&GO_text[1],1);
	Zero_Torque_Mode(&GO_text[2],2);
	Zero_Torque_Mode(&GO_text[3],3);
}



