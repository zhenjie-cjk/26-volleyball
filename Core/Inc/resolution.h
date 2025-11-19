#ifndef __RESOLUTION_H__
#define __RESOLUTION_H__

#define THREE_WHEEL

/*四轮解算*/
#ifdef FOUR_WHEEL

#define WHEEL_BASE_MM    476.11f      // 轮子几何中心到车体中心的距离 L（mm）
#define WHEEL_RADIUS_MM   76.5f      // 轮子半径，仅在你想转 rpm 时用
typedef float kinematic_t;
extern kinematic_t wheel_rc[4];
#define K_SQRT2_2  (0.70710678f)    // √2/2
#define K_L        ((kinematic_t)WHEEL_BASE_MM)



void omni_x_ik(kinematic_t wheel[4]);
float mmps_to_rpm(kinematic_t mmps);

#endif



/*三轮解算*/
#ifdef THREE_WHEEL


extern double V1,V2,V3,V4;

void calc_speed(void);
void calc_V(void);
void calculate_Init(void);
void calculate_go(void);

//#define WHEEL_BASE_MM    424.38f      // 轮子几何中心到车体中心的距离 L（mm）
//#define WHEEL_RADIUS_MM   76.5f      // 轮子半径，仅在你想转 rpm 时用
//typedef float kinematic_t;
//extern kinematic_t wheel_rc[3];
//#define K_L        ((kinematic_t)WHEEL_BASE_MM)



//void omni_x_ik(kinematic_t wheel[3]);
//float mmps_to_rpm(kinematic_t mmps);


#endif

#endif


