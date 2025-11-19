/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.h
  * @brief   This file contains all the function prototypes for
  *          the can.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CAN_H__
#define __CAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */
#include "pid.h"
/* USER CODE END Includes */

extern CAN_HandleTypeDef hcan1;

/* USER CODE BEGIN Private defines */
	
	
//3508鐢垫満
typedef struct{
	
	uint16_t angle;//鐢垫満杞瓙鏈烘瑙掑害
	uint16_t last_angle;//鐢垫満涓婁竴娆¤浆瀛愭満姊拌搴?
	int32_t total_angle;//鐢垫満鎬昏搴?
	float last_current;//鐢垫満鐨勪笂涓€娆＄數娴?
	float real_current;//鐢垫祦
	int16_t speed_rpm;//鐢垫満杞瓙閫熷害	
	int16_t speed_rpm_filtered;
}motor_measure_t;
//ID
typedef enum{
	
	CAN_CHASSIS_ALL_ID = 0x200,
	CAN_2006_M1_ID = 0x201,
	CAN_2006_M2_ID = 0x202,
	CAN_2006_M3_ID = 0x203,
	CAN_2006_M4_ID = 0x204,
    CAN_2006_M5_ID = 0x205,
	CAN_2006_M6_ID = 0x206,
	CAN_2006_M7_ID = 0x207,
	CAN_2006_M8_ID = 0x208,    // 6020鐢垫満4鍙嶉ID
    CAN_6020_ANGLE_MAX = 8192, 
	CAN_6020_MAX_CURRENT =3000,
}ID;

// 澹版槑鐢垫満鏁扮粍锛堝閮ㄥ彲瑙侊級
extern CAN_TxHeaderTypeDef chassis_tx_message;
extern motor_measure_t moto_chassis[8];

// 澹版槑PID鎺у埗鍣?
extern PID_t Motor1, Motor2, Motor3; // 3508鐢垫満PID

// 鍑芥暟澹版槑
void CAN_Filter_Init(void);
void send_chassis_cur1_4(int16_t motor1, int16_t motor2, int16_t motor3);
void get_total_angle(motor_measure_t *p , uint16_t max_angle);
void get_motor_measure(motor_measure_t *ptr, uint8_t *Data);
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
	
	
	
	
//extern uint8_t vofa_flag ;
//extern	float w,x,y;
//typedef struct{
//    uint16_t angle;                  // 0-8191
//    uint8_t last_angle;
//	uint32_t total_angle;
//	int16_t rpm;
//    uint16_t torque;
//    uint8_t temp;
//}motor_measure_t;


//extern  motor_measure_t moto_chassis[8];
//extern  int16_t gCurrent[4] ;  //�������
/* USER CODE END Private defines */

void MX_CAN1_Init(void);

/* USER CODE BEGIN Prototypes */
//void CAN_Filter_Init(void);
//void get_motor_measure(motor_measure_t *motor, uint8_t rx_data[8]);
//void get_total_angle(motor_measure_t *p);
//void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
//void HAL_TIM6_Callback(void);
//void CAN_DJI_TX(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __CAN_H__ */

