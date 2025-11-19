/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
/* Includes ------------------------------------------------------------------*/
#include "can.h"

/* USER CODE BEGIN 0 */
#include "pid.h"
#include "vofa.h"
#include "usart.h"
#include "bsp_rc.h"
#include "resolution.h"  
#define ABS(x)  ((x) < 0 ? -(x) : (x))




#define ALPHA 0.3f

CAN_HandleTypeDef hcan1;
CAN_TxHeaderTypeDef  chassis_tx_message;
uint8_t chassis_can_send_data[8] = {0};  //鍙戦€佹暟鎹紦鍐?
uint8_t data_current[8] = {0};

motor_measure_t moto_chassis[8] = {0};

//3508
extern PID_t Motor1;
extern PID_t Motor2;
extern PID_t Motor3;
//extern PID_t Motor4;

//CAN杩囨护鍣ㄥ垵濮嬪寲
void CAN_Filter_Init(void)
{

    CAN_FilterTypeDef can_filter_st;
    can_filter_st.FilterActivation = ENABLE;
    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
    can_filter_st.FilterIdHigh = 0x0000;
    can_filter_st.FilterIdLow = 0x0000;
    can_filter_st.FilterMaskIdHigh = 0x0000;
    can_filter_st.FilterMaskIdLow = 0x0000;
    can_filter_st.FilterBank = 0;
    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
    can_filter_st.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(&hcan1, &can_filter_st);
    HAL_CAN_Start(&hcan1);
    HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
}

//3508鐢垫満鎺у埗鎸囦护鍙戦€佸嚱鏁?
void send_chassis_cur1_4(int16_t motor1, int16_t motor2, int16_t motor3)
{
    uint32_t send_mail_box; //鍙戦€侀偖绠?
	chassis_tx_message.StdId = CAN_CHASSIS_ALL_ID;
	chassis_tx_message.IDE = CAN_ID_STD;
	chassis_tx_message.RTR = CAN_RTR_DATA;
	chassis_tx_message.DLC = 0x08;
	data_current[0] = motor1 >> 8;
	data_current[1] = motor1;
	data_current[2] = motor2 >> 8;
	data_current[3] = motor2;
	data_current[4] = motor3 >> 8;
	data_current[5] = motor3;
//	data_current[6] = motor4 >> 8;
//	data_current[7] = motor4;

    HAL_CAN_AddTxMessage(&hcan1, &chassis_tx_message, data_current, &send_mail_box);
}

//鑾峰彇鎬昏搴?
void get_total_angle(motor_measure_t *p , uint16_t max_angle)
{
  int res1,res2,delta;
  if(p->angle < p->last_angle){
  res1 = p->angle - p->last_angle + max_angle;  //姝?
  res2 = p->angle - p->last_angle;  //鍙?
 }else{
  res1 = p->angle - p->last_angle - max_angle;  //鍙?
  res2 = p->angle - p->last_angle;  //姝?
 }
 if(ABS(res1) < ABS(res2))
 {delta = res1;}
 else
 {delta = res2;}
 
 p->total_angle += delta;
 p->last_angle = p->angle;
}

// 瑙ｆ瀽3508鐢垫満鍙嶉鏁版嵁
void get_motor_measure(motor_measure_t *ptr, uint8_t *Data)
{
  ptr->last_angle = ptr->angle;
  ptr->angle = (uint16_t)(Data[0] << 8|Data[1]);
  
  int16_t raw_speed = (int16_t)(Data[2] << 8 | Data[3]);
  ptr->speed_rpm = raw_speed;
	
  if(ptr->speed_rpm_filtered == 0)
  {
    ptr->speed_rpm_filtered = raw_speed;
  }else{
    ptr->speed_rpm_filtered = (int16_t)(ALPHA * raw_speed + (1 - ALPHA) * ptr->speed_rpm_filtered);
  }
	
  int16_t current_raw = (int16_t)(Data[4] << 8 | Data[5]);
  ptr->real_current = current_raw * 5.0f / 16384.0f;
}
//鍥炶皟鍑芥暟
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rx_header;
    uint8_t rx_data[8] = {0};

    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);

    switch(rx_header.StdId)
    {
    case CAN_2006_M1_ID:
    case CAN_2006_M2_ID:
    case CAN_2006_M3_ID:
    case CAN_2006_M4_ID:
	case CAN_2006_M5_ID:
    case CAN_2006_M6_ID:
//    case CAN_2006_M7_ID:
//    case CAN_2006_M8_ID:
        {
            uint8_t i = rx_header.StdId - CAN_2006_M1_ID;
            get_motor_measure(&moto_chassis[i], rx_data);
            get_total_angle(&moto_chassis[i],16384);
		    break;
        }
        default:
		{
            break;
    }
  }
}






























//motor_measure_t moto_chassis[8]={0};
//int16_t gCurrent[4] = {0};  //�������
//extern float   target_spd[4];
//uint8_t vofa_flag ;
//float w,x,y;
///*滤波*/
//typedef struct 
//{
//	float y;
//	float a;   // alpha = dt/(RC+dt)
//} lpf1_t;
//	
//	
//// 初始化
//lpf1_t spd_lpf ;   // 50 Hz@1 kHz

///*
//@简介：can通信对接收的设置
//@参数：无
//@返回：无
//*/
//void CAN_Filter_Init(void)
//{

//    CAN_FilterTypeDef can_filter_st;
//    can_filter_st.FilterActivation = ENABLE;
//    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
//    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
//    can_filter_st.FilterIdHigh = 0x0000;
//    can_filter_st.FilterIdLow = 0x0000;
//    can_filter_st.FilterMaskIdHigh = 0x0000;
//    can_filter_st.FilterMaskIdLow = 0x0000;
//    can_filter_st.FilterBank = 0;
//    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
//    can_filter_st.SlaveStartFilterBank = 14;

//    HAL_CAN_ConfigFilter(&hcan1, &can_filter_st);
//    HAL_CAN_Start(&hcan1);
//    HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
///*
//    can_filter_st.FilterBank = 14;
//    HAL_CAN_ConfigFilter(&hcan2, &can_filter_st);
//    HAL_CAN_Start(&hcan2);
//    HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO0_MSG_PENDING);
//*/
//}


///*
//@简介：获取转速
//@参数：电机结构体地址；接收信息的数组
//@返回：无
//*/
//void get_motor_measure(motor_measure_t *motor, uint8_t rx_data[8])
//{
//			
////	spd_lpf.a= 0.9523f;
////	spd_lpf.y= 0;

//// 中断里 1 kHz 调用
////	float raw_spd = (int16_t)((rx_data[2] << 8) | (rx_data[3]));    // 原始转速 rpm
////	spd_lpf.y += spd_lpf.a * (raw_spd - spd_lpf.y);

//    motor->angle  = ((rx_data[0] << 8) | (rx_data[1]));
//    motor->rpm    = (int16_t)((rx_data[2] << 8) | (rx_data[3]));
//    motor->torque = ((rx_data[4]<<8) | (rx_data[5]));
//    motor->temp   =  rx_data[6];
//}

///*
//@简介：获取总转角
//@参数：电机结构体地址
//@返回：无
//*/
//void get_total_angle(motor_measure_t *p)
//{
//    int res1, res2, delta;
//    if(p->angle < p->last_angle) {      
//       res1 = p->angle + 8192 - p->last_angle;  
//       res2 = p->angle - p->last_angle;            
//    } else {   //angle > last
//       res1 = p->angle - 8192 - p->last_angle ;
//       res2 = p->angle - p->last_angle;          
//    }

//    if(ABS(res1) < ABS(res2))
//       delta = res1;
//    else
//       delta = res2;

//    p->total_angle += delta;
//    p->last_angle = p->angle;

//}
///*
//@简介：can接收回调函数，将接收到的值通过调用get_motor_measure和get_total_angle函数来赋给结构体
//@参数：can的句柄
//@返回：无
//*/
// void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
//{
//    CAN_RxHeaderTypeDef rx_header;
//    uint8_t rx_data[8];

//    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rx_data);

//    switch(rx_header.StdId)
//    {
//    case 0x201:
//    case 0x202:
//    case 0x203:
//    case 0x204:
//    case 0x205:
//    case 0x206:
//    case 0x207:
//    case 0x208:
//        {
//            static uint8_t i = 0;
//            //get motor id
//            i = rx_header.StdId - 0x201;
//            get_motor_measure(&moto_chassis[i], rx_data);
//            get_total_angle(&moto_chassis[i]);
//            // detect_hook( motor_dir1_TOE + i);
//            break;
//        }
//    default:
//        {
//            break;
//        }
//    }

//}
///*
//@简介：调用解算来获取各轮速度，调用pid函数，之后再通过can发送
//@参数：无
//@返回：无
//*/

//void HAL_TIM6_Callback(void)
//{
////                   // 1 kHz
////	omni_x_ik(&wheel_rc); //解算各轮速度
////		
////		
////	for (int i = 0; i < 4;i++) 
////	{
////		target_spd[i]=mmps_to_rpm(wheel_rc[i])*40;
////	}
////		
////    for (int i = 0; i < 4;i++)
////    {
////        
////		// 1.位置环
////		//float target_rpm = pid_calc(&pid_angle[i], target_angle[i], moto_chassis[i].total_angle);

////		// 2. 速度环：前馈pid
////		gCurrent[i] = (int16_t)speed_loop_ctrl(&pid_spd[i], target_spd[i], moto_chassis[i].rpm);

////    }

////	CAN_DJI_TX();
////		       /* 每 2ms 上传一次 VOFA */
////    static uint16_t cnt = 0;
////    if (++cnt >= 20) 
////	{        // 10 kHz / 20 =500 Hz
////		vofa_send_frame(target_spd[0], moto_chassis[0].rpm);
////        vofa_flag = 1;      
////        cnt = 0;
////	}
//	
//}

////@简介：发送值到电机
////@参数：无
////@返回：无
//void CAN_DJI_TX(void)
//{
//	CAN_TxHeaderTypeDef tx;
//    uint8_t             data[8];
//    uint32_t            box;
//    tx.StdId   = 0x200;                    
//    tx.IDE     = CAN_ID_STD;
//    tx.RTR     = CAN_RTR_DATA;
//    tx.DLC     = 8;
//        
//    data[0] = (gCurrent[0] >> 8 )& 0xFF;  data[1] = gCurrent[0]& 0xFF;
//    data[2] = (gCurrent[1] >> 8 )& 0xFF;  data[3] = gCurrent[1]& 0xFF;
//    data[4] = (gCurrent[2] >> 8 )& 0xFF;  data[5] = gCurrent[2]& 0xFF;
//    data[6] = (gCurrent[3] >> 8 )& 0xFF;  data[7] = gCurrent[3]& 0xFF;
//    HAL_CAN_AddTxMessage(&hcan1, &tx, data, &box);
//}
/* USER CODE END 0 */

CAN_HandleTypeDef hcan1;

/* CAN1 init function */
void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 3;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_11TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = DISABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOD_CLK_ENABLE();
    /**CAN1 GPIO Configuration
    PD0     ------> CAN1_RX
    PD1     ------> CAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_0;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* CAN1 interrupt Init */
    HAL_NVIC_SetPriority(CAN1_TX_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_TX_IRQn);
    HAL_NVIC_SetPriority(CAN1_RX0_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN1 GPIO Configuration
    PD0     ------> CAN1_RX
    PD1     ------> CAN1_TX
    */
    HAL_GPIO_DeInit(GPIOD, GPIO_PIN_0|GPIO_PIN_1);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(CAN1_TX_IRQn);
    HAL_NVIC_DisableIRQ(CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
