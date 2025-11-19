#include "stm32f4xx.h"                  // Device header
#include "resolution.h"  
#include "bsp_rc.h"
#include "pid.h"
#include "can.h"
#include <math.h>

#ifdef FOUR_WHEEL
kinematic_t wheel_rc[4];


/* 逆运动学：输入 vx, vy (mm/s) , omega (mrad/s) ；输出 wheel[4] (mm/s) */
void omni_x_ik(kinematic_t wheel[4])
{
	
	
	kinematic_t	omega  = -rc.ch[0]/400;  //角速度需要除以一个系数，不然转动滑轮会让车快速旋转 
	kinematic_t	vy     =  rc.ch[1];   	 // 右横摇杆  ← 1024 ~ +1023 →
	kinematic_t	vx     = -rc.ch[2];      // 右纵摇杆

    kinematic_t tmp1 = K_SQRT2_2 * (vx + vy);
    kinematic_t tmp2 = K_SQRT2_2 * (vx - vy);
    kinematic_t ow   = omega * K_L;


    /* 赋值顺序：右前、左前、左后、右后 */
    wheel[1] = tmp1 + ow;   // RF
    wheel[0] = -tmp2 + ow;  // LF
    wheel[2] = -tmp1 + ow;  // LB
    wheel[3] = tmp2 + ow;   // RB
}

/* 如需把 mm/s 转成电机 rpm */
float mmps_to_rpm(kinematic_t mmps)
{
    return (float)(mmps * 60.0f / (2.0f * 3.1415926f * WHEEL_RADIUS_MM));
}

#endif

#ifdef THREE_WHEEL






static int32_t Vx = 0,Vy = 0,w = 0;
static double V1 = 0,V2 = 0,V3 = 0;

static PID_t Motor1, Motor2, Motor3; // 3508閫熷害鐜疨ID

static const rc_info_t *RC = NULL;
PID_t speed_pid;  
static int16_t Speed1, Speed2, Speed3;
extern motor_measure_t moto_chassis[8];



#define L 424.38f
#define R 88.0f
#define cos30  0.866
#define sin30  0.500

#define Pi 3.14159265f


void calc_speed(void)
{
  const rc_info_t *rc = get_remote_control_point();
	
  Vx = -rc->ch[2] * 60;
  Vy = rc->ch[1] * 60;
  w = -rc->ch[0] / 10;
	
  V1 = Vx * 0 + Vy + L * w;
  V2 = -Vx * cos30 - Vy * sin30 + L * w;
  V3 = Vx * cos30 - Vy * sin30 + L * w;
}

void calc_V(void)
{
  V1 = V1 / R * (60.0f / (2 * Pi));
  V2 = V2 / R * (60.0f / (2 * Pi));
  V3 = V3 / R * (60.0f / (2 * Pi));	
}

void calculate_Init(void)
{  
  CAN_Filter_Init();
  dbus_uart_init();
  // 鍒濆鍖?508閫熷害鐜疨ID鍙傛暟
  PID_Init(&Motor1, 12.0f, 0.3f, 0.6f, 0.1f, 10000); // 绀轰緥鍙傛暟锛岄渶璋冭瘯
  PID_Init(&Motor2, 12.0f, 0.3f, 0.6f, 0.1f, 10000);
  PID_Init(&Motor3, 12.0f, 0.2f, 0.6f, 0.1f, 10000);

}

void calculate_go(void)
{
 calc_speed();
 RC = get_remote_control_point();
 calc_V ();
 
 // PID鏇存柊
 PID_Update(&Motor1, V1, moto_chassis[0].speed_rpm_filtered);
 PID_Update(&Motor2, V2, moto_chassis[1].speed_rpm_filtered);
 PID_Update(&Motor3, V3, moto_chassis[2].speed_rpm_filtered);

 // 杈撳嚭鐢垫祦
 Speed1 = (int16_t)Motor1.Output;
 Speed2 = (int16_t)Motor2.Output;
 Speed3 = (int16_t)Motor3.Output;

 send_chassis_cur1_4(Speed1, Speed2, Speed3);
}


//kinematic_t wheel_rc[3];


///* 逆运动学：输入 vx, vy (mm/s) , omega (mrad/s) ；输出 wheel[4] (mm/s) */
//void omni_x_ik(kinematic_t wheel[3])
//{
//	
//	
//	
//	
//	
//	kinematic_t	omega  = -rc.ch[0]/400;  //角速度需要除以一个系数，不然转动滑轮会让车快速旋转 
//	kinematic_t	vy     =  rc.ch[1];   	 // 右横摇杆  ← 1024 ~ +1023 →
//	kinematic_t	vx     = -rc.ch[2];      // 右纵摇杆

//    kinematic_t ow   = omega * K_L;


//    /* 赋值顺序：右前、左前、左后、右后 */
//    wheel[0] = vy + ow;   // RF
//    wheel[1] = -vx*0.866f-vy*0.5f + ow;  // LF
//    wheel[2] = vx*0.866f+vy*0.5f + ow;  // LB
// }

///* 如需把 mm/s 转成电机 rpm */
//float mmps_to_rpm(kinematic_t mmps)
//{
//    return (float)(mmps * 60.0f / (2.0f * 3.1415926f * WHEEL_RADIUS_MM));
//}



#endif




