#include "usart.h"
#include "motor_control.h"
#include "crc_ccitt.h"
#include "stdio.h"

#define SATURATE(_IN, _MIN, _MAX) {\
 if (_IN < _MIN)\
 _IN = _MIN;\
 else if (_IN > _MAX)\
 _IN = _MAX;\
 } 


//uint32_t crc32_core(uint32_t* ptr, uint32_t len)
//{
//    uint32_t xbit = 0;
//    uint32_t data = 0;
//    uint32_t CRC32 = 0xFFFFFFFF;
//    const uint32_t dwPolynomial = 0x04c11db7;
//    for (uint32_t i = 0; i < len; i++)
//    {
//        xbit = 1 << 31;
//        data = ptr[i];
//        for (uint32_t bits = 0; bits < 32; bits++)
//        {
//            if (CRC32 & 0x80000000)
//            {
//                CRC32 <<= 1;
//                CRC32 ^= dwPolynomial;
//            }
//            else
//                CRC32 <<= 1;
//            if (data & xbit)
//                CRC32 ^= dwPolynomial;

//            xbit >>= 1;
//        }
//    }
//    return CRC32;
//}

int modify_data(MOTOR_send *motor_s)
{
    motor_s->hex_len = 17;
    motor_s->motor_send_data.head[0] = 0xFE;
    motor_s->motor_send_data.head[1] = 0xEE;
	
//		SATURATE(motor_s->id,   0,    15);
//		SATURATE(motor_s->mode, 0,    7);
		SATURATE(motor_s->K_P,  0.0f,   25.599f);
		SATURATE(motor_s->K_W,  0.0f,   25.599f);
		SATURATE(motor_s->T,   -127.99f,  127.99f);
		SATURATE(motor_s->W,   -804.00f,  804.00f);
		SATURATE(motor_s->Pos, -411774.0f,  411774.0f);

    motor_s->motor_send_data.mode.id   = motor_s->id;
    motor_s->motor_send_data.mode.status  = motor_s->mode;
    motor_s->motor_send_data.comd.k_pos  = motor_s->K_P/25.6f*32768;
    motor_s->motor_send_data.comd.k_spd  = motor_s->K_W/25.6f*32768;
    motor_s->motor_send_data.comd.pos_des  = motor_s->Pos/6.2832f*32768;
    motor_s->motor_send_data.comd.spd_des  = motor_s->W/6.2832f*256;
    motor_s->motor_send_data.comd.tor_des  = motor_s->T*256;
    motor_s->motor_send_data.CRC16 = crc_ccitt(0, (uint8_t *)&motor_s->motor_send_data, 15);
    return 0;
}

int extract_data(MOTOR_recv *motor_r)
{
    if(motor_r->motor_recv_data.CRC16 !=
        crc_ccitt(0, (uint8_t *)&motor_r->motor_recv_data, 14)){
        // printf("[WARNING] Receive data CRC error");
        motor_r->correct = 0;
        return motor_r->correct;
    }
    else
		{
        motor_r->motor_id = motor_r->motor_recv_data.mode.id;
        motor_r->mode = motor_r->motor_recv_data.mode.status;
        motor_r->Temp = motor_r->motor_recv_data.fbk.temp;
        motor_r->MError = motor_r->motor_recv_data.fbk.MError;
        motor_r->W = ((float)motor_r->motor_recv_data.fbk.speed/256)*6.2832f ;
        motor_r->T = ((float)motor_r->motor_recv_data.fbk.torque) / 256;
        motor_r->Pos = ((float)motor_r->motor_recv_data.fbk.pos) / 32768*6.2832f/6.33f;
				motor_r->footForce = motor_r->motor_recv_data.fbk.force;
				motor_r->correct = 1;
        return motor_r->correct;
    }
}

HAL_StatusTypeDef SERVO_Send_recv(MOTOR_send *pData, MOTOR_recv *rData)
{
    uint16_t rxlen = 0;
    modify_data(pData);
	SET_485_DE_RE_UP();
    HAL_UART_Transmit(&huart6, (uint8_t *)pData, sizeof(pData->motor_send_data), 10); 	
	SET_485_DE_RE_DOWN();
	HAL_UARTEx_ReceiveToIdle(&huart6, (uint8_t *)rData, sizeof(rData->motor_recv_data), &rxlen, 10);
	if(rxlen == 0)
	return HAL_TIMEOUT;
	if(rxlen != sizeof(rData->motor_recv_data))
	return HAL_ERROR;
	uint8_t *rp = (uint8_t *)&rData->motor_recv_data;
    if(rp[0] == 0xFD && rp[1] == 0xEE)
    {
        rData->correct = 1;
        extract_data(rData);
        return HAL_OK;
    }
    
    return HAL_ERROR;
}
/*对上面的函数进行的改动：
modify_data 函数：无

extract_data 函数：
motor_r->Pos = ((float)motor_r->motor_recv_data.fbk.pos) / 32768*6.2832f/6.33f 这里加了 *6.2832f/6.33f
所以使用时注意，输出值为输出轴的角度

*/

/*
移植需要移植的结构体：
typedef struct 
{
	MOTOR_send cmd;  //发送的指令
    MOTOR_recv data; //接收的数据

    unsigned short id;
    float K_P;
    float K_W;
	float init_pos;
	float T_PidOut ;

}GO_t

*/



HAL_StatusTypeDef SERVO_Receive(MOTOR_recv *rData)
{
    uint16_t rxlen = 0;
	SET_485_DE_RE_DOWN();
	HAL_UARTEx_ReceiveToIdle(&huart6, (uint8_t *)rData, sizeof(rData->motor_recv_data), &rxlen, 10);
	if(rxlen == 0)
	return HAL_TIMEOUT;
	if(rxlen != sizeof(rData->motor_recv_data))
	return HAL_ERROR;
	uint8_t *rp = (uint8_t *)&rData->motor_recv_data;
    if(rp[0] == 0xFD && rp[1] == 0xEE)
    {
        rData->correct = 1;
        extract_data(rData);
        return HAL_OK;
    }
    
    return HAL_ERROR;
}


//@简介：位置模式（位置环）
//@参数：GO_t 结构体指针，Pos 目标角度（输出轴角度 单位 rad） ，K_p 位置环刚度
//@返回：无
void Position_Mode(GO_t *GO ,unsigned short id ,float Pos, float K_p, float K_w )
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = 0;
	GO->cmd.K_P = K_p;
	GO->cmd.Pos = (Pos + GO->Init_Pos) * 6.33f; //减速比为6.33
	GO->cmd.K_W = K_w;
	GO->cmd.W   = 0;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}

//@简介：速度模式
//@参数：GO_t 结构体指针，W 目标角速度 （单位 rad/s） ，K_d 速度环刚度（阻尼）
//@返回：无
void Speed_Mode(GO_t *GO ,unsigned short id ,float W, float K_d )
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = 0;
	GO->cmd.K_P = 0;
	GO->cmd.Pos = 0;
	GO->cmd.K_W = K_d;
	GO->cmd.W   = W;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}

//@简介：阻尼模式
//@参数：GO_t 结构体指针 ，K_d 速度环刚度（阻尼）
//@返回：无
void Damping_Mode(GO_t *GO ,unsigned short id ,float K_d )
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = 0;
	GO->cmd.K_P = 0;
	GO->cmd.Pos = 0;
	GO->cmd.K_W = K_d;
	GO->cmd.W   = 0;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}


//@简介：力矩模式
//@参数：GO_t 结构体指针 ，T 前馈力矩（单位 N*m）
//@返回：无
//@注意：T值在空载时不要给太大，否则会一直加速，一直达不到目标力矩，比较危险
void Torque_Mode(GO_t *GO ,unsigned short id ,float T )
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = T;
	GO->cmd.K_P = 0;
	GO->cmd.Pos = 0;
	GO->cmd.K_W = 0;
	GO->cmd.W   = 0;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}

//@简介：零力矩模式
//@参数：GO_t 结构体指针 
//@返回：无
//@说明：零力矩模式相比不上电转的阻力更小
void Zero_Torque_Mode(GO_t *GO ,unsigned short id)
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = 0;
	GO->cmd.K_P = 0;
	GO->cmd.Pos = 0;
	GO->cmd.K_W = 0;
	GO->cmd.W   = 0;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}

//@简介：力位混合模式(相对位置)
//@参数：GO_t 结构体指针 ，T 前馈力矩 ，K_p 位置环刚度，Pos 目标角度 ，K_d 速度环刚度（阻尼），W 目标角速度 
//@返回：无
//@说明：力矩计算公式：tau = T + K_p( Pos - p(实际位置) ) + K_d( W - w(实际角速度))
void Force_Position_Mix_Mode_Relative(GO_t *GO ,unsigned short id ,float T ,float K_p ,float Pos ,float K_d ,float W)
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = T;
	GO->cmd.K_P = K_p;
	GO->cmd.Pos = (Pos + GO->Init_Pos) * 6.33f ; //减速比是6.33
	GO->cmd.K_W = K_d;
	GO->cmd.W   = W;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}

//@简介：力位混合模式(绝对位置)
//@参数：GO_t 结构体指针 ，T 前馈力矩 ，K_p 位置环刚度，Pos 目标角度 ，K_d 速度环刚度（阻尼），W 目标角速度 
//@返回：无
//@说明：力矩计算公式：tau = T + K_p( Pos - p(实际位置) ) + K_d( W - w(实际角速度))
void Force_Position_Mix_Mode_Absolute(GO_t *GO ,unsigned short id ,float T ,float K_p ,float Pos ,float K_d ,float W)
{
	GO->cmd.id  = id;
	GO->cmd.mode= 1;
	GO->cmd.T   = T;
	GO->cmd.K_P = K_p;
	GO->cmd.Pos = Pos  * 6.33f; //减速比是6.33
	GO->cmd.K_W = K_d;
	GO->cmd.W   = W;
//	SERVO_Send_recv(&GO->cmd,&GO->data);
	
}

//@简介：GO-8010-6 电机记录初始位置
//@参数：GO_t 结构体指针
//@返回：无
void GO_Init(GO_t *GO)
{
	GO->Init_Pos = GO->data.Pos;
}

void SEND_PID(GO_t* GO_PID )
{
	SERVO_Send_recv(&GO_PID->cmd,&GO_PID->data);

}
