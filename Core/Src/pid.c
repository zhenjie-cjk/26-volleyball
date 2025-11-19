#include "pid.h"


float Difout;
float a = 0.8;

void PID_Init(PID_t *pid, float kp, float ki, float kd, float kf, float integral_limit)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
	pid->Kf = kf;

    pid->IntegralLimit = integral_limit;
    pid->Target = 0;
    pid->Actual = 0;
    pid->Error = 0;
    pid->LastError = 0;
    pid->Integral = 0;
    pid->Output = 0;
    pid->LastTarget = 0;
    pid->LastActual = 0;
	
}

void PID_Update(PID_t *pid,float target,float measure)
{
	pid->Target = target;
	pid->Actual = measure;
	
    pid->Error = pid->Target - pid->Actual;

    pid->Integral += pid->Error;
    // 绉垎闄愬箙
    if (pid->Integral > pid->IntegralLimit) pid->Integral = pid->IntegralLimit;
    if (pid->Integral < -pid->IntegralLimit) pid->Integral = -pid->IntegralLimit;
    // PID璁＄畻
    float p_out = pid->Kp * pid->Error;
    float i_out = pid->Ki * pid->Integral;
//    float d_out = pid->Kd * (pid->Error - pid->LastError);
    float gradient = ((pid->Target - pid->LastTarget) - (pid->Actual - pid->LastActual));
	float d_raw = pid->Kd * gradient;
	
	Difout = (1 - a) * d_raw + a * Difout;

	float f_out = pid->Kf * pid->Target;
	
    pid->Output = f_out + p_out + i_out + Difout;
	
    pid->LastError = pid->Error;
	pid->LastTarget = pid->Target;
    pid->LastActual = pid->Actual;

}


























// float FF_GAIN =0.15;

// PID_t   pid_spd[4] = {0};   // 4 路速度环 PID
// float   target_angle[4]={0};
// float   target_spd[4]={0}; 
// 
///*
//@简介:速度环pid计算
//@参数：pid参数结构体，目标转速，反馈转速
//@反馈：电流值
//*/

//float pid_calc(PID_t *pid, float set, float fdb)
//{
//    float err = set - fdb;

//    /* 积分 */
//    pid->integral += pid->ki * err;
//    /* 积分限幅 */
//    if (pid->integral >  pid->max_i) pid->integral =  pid->max_i;
//    if (pid->integral < -pid->max_i) pid->integral = -pid->max_i;

//    /* 微分 */
//    float derivative = err - pid->last_err;
//    pid->last_err    = err;

//    /* 输出 */
//    float out = pid->kp * err + pid->integral + pid->kd * derivative;
//    /* 输出限幅 */
//    if (out >  pid->max_out) out =  pid->max_out;
//    if (out < -pid->max_out) out = -pid->max_out;

//    return out;
//}

//float speed_loop_ctrl(PID_t *pid, float target_rpm, float actual_rpm)
//{
//    /* 1. 前馈：直接给出理论电流 */
//    float feed_forward = target_rpm * FF_GAIN;

//    /* 2. PID：只消残差 */
//    float pid_out = pid_calc(pid, target_rpm, actual_rpm);

//    /* 3. 合并 + 硬限幅（C620 峰值 20 A → 16384） */
//    float total = feed_forward + pid_out;
//    if (total > 16384.0f) total = 16384.0f;
//    if (total < -16384.0f) total = -16384.0f;

//    return total;
//}


//void pid_init (void)
//{


//    pid_spd[0].kp   = 0.8f;   
//    pid_spd[0].ki   = 0.00f;
//    pid_spd[0].kd   = 0.0f;  
//    pid_spd[0].max_out = 16000; 
//    pid_spd[0].max_i   = 2000; 

//	pid_spd[1].kp   = 0.8f;   // 先给经验值
//    pid_spd[1].ki   = 0.00f;
//    pid_spd[1].kd   = 0.0f;   // 速度环一般不用微分
//    pid_spd[1].max_out = 16000; // ≈14.6 A
//    pid_spd[1].max_i   = 2000; // 积分限 5 A

//	pid_spd[2].kp   = 0.8f;   
//    pid_spd[2].ki   = 0.00f;
//    pid_spd[2].kd   = 0.0f;  
//    pid_spd[2].max_out = 16000; 
//    pid_spd[2].max_i   = 2000; 

//	pid_spd[3].kp   = 0.8f;   // 先给经验值
//    pid_spd[3].ki   = 0.00f;
//    pid_spd[3].kd   = 0.0f;   // 速度环一般不用微分
//    pid_spd[3].max_out = 16000; // ≈14.6 A
//    pid_spd[3].max_i   = 2000; // 积分限 5 A



////    pid_angle[i].kp   = 0.0f;   // 先给个小值，后续调
////    pid_angle[i].ki   = 0.0f;
////    pid_angle[i].kd   = 0.0f;
////    pid_angle[i].max_out = 500; // 最大输出速度（rpm），限幅
////    pid_angle[i].max_i   = 0;   // 一般不用积分


//}
//	

