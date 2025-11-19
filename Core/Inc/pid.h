#ifndef __PID_H__
#define __PID_H__

//typedef struct {
//    float kp, ki, kd;
//    float integral;
//    float last_err;
//    float max_out;   // ����޷�
//    float max_i;     // �����޷�
//} PID_t;


//extern  PID_t   pid_angle[4] ; // �ǶȻ�
//extern PID_t   pid_spd[4] ;   // 4 ·�ٶȻ� PID
//extern float   target_angle[4];
//extern float   target_spd[4]; 
//extern float FF_GAIN ;


//void pid_init (void);
//float pid_calc(PID_t *pid, float set, float fdb);
//float speed_loop_ctrl(PID_t *pid, float target_rpm, float actual_rpm);




typedef struct
{
    float Target;           // 目标�?
    float Actual;           // 实际�?
    float Kp;               // 比例系数
    float Ki;               // 积分系数
    float Kd;               // 微分系数
	float Kf;               //前馈系数
    float Error;            // 当前误差
    float LastError;        // 上次误差
    float Integral;         // 积分�?
    float IntegralLimit;    // 积分限幅
    float Output;           // 输出�?
    float LastTarget;           // 目标�?
    float LastActual;           // 实际�?
	
} PID_t;

void PID_Init(PID_t *pid, float kp, float ki, float kd, float kf, float integral_limit);
void PID_Update(PID_t *pid,float target,float measure);


#endif


