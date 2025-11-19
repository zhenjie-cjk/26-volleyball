//#include "vofa.h"
//#include "pid.h"
//#include "can.h"
//#include "resolution.h"     
//#include "bsp_rc.h"
//#include <string.h>
//#include <stdio.h>
//#include <stdlib.h>

//extern UART_HandleTypeDef huart3;
//static float *kp, *ki, *kd, *tv ,*ff;




//#define VOFA_BUF_LEN 128


//static uint8_t dma_buf[2][VOFA_BUF_LEN];
//static volatile uint8_t buf_index = 0;
//static volatile uint8_t tx_busy = 0;


/* 上传波形 */
//void vofa_send_frame(float target, int actual)
//{
//    int len = snprintf((char *)dma_buf, VOFA_BUF_LEN,
//                       "%.2f,%d,%.2f,%d\n", target, actual,pid_spd[0].kp,gCurrent[0]);


//    HAL_UART_Transmit_DMA(&huart3, dma_buf, len);
//}
//void vofa_send_frame(float target, int actual)
//{
//    if (tx_busy) return;  // 如果上一次还没发完，直接跳过这一帧

//    uint8_t *buf = dma_buf[buf_index];
//    int len = snprintf((char *)buf, VOFA_BUF_LEN,
//                       "%.2f,%d,%.2f,%d,%d,%.2f,%.2f\r\n",
//                       target, actual, pid_spd[0].kp, gCurrent[0],rc.ch[1],wheel_rc[0],FF_GAIN);

//    tx_busy = 1;
//    HAL_UART_Transmit_DMA(&huart3, buf, len);
//}

//void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
//{
//    if (huart == &huart3) {
//        tx_busy = 0;
//        buf_index = !buf_index;  // 切换缓冲区
//    }
//}



///* 接收改 PID */
//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
//{
//    static uint8_t rx_byte = 0;
//    static char cmd[32] = {0};
//    static uint8_t idx = 0;

//    if (huart->Instance == USART3)
//    {
//        if (rx_byte == '\n' || rx_byte == '\r')
//        {
//            cmd[idx] = 0;
//            float p, i, d, v ,f;
//            if (sscanf(cmd, "p%f i%f d%f v%f f%f", &p, &i, &d,&v,&f) == 4)
//            {
//                *kp = p; *ki = i; *kd = d; *tv = v; *ff = f;

//				
//				char ack[48];
//int n = snprintf(ack, sizeof(ack), "#OK p=%.2f i=%.3f d=%.3f v=%.2f\r\n", p, i, d,v);
//HAL_UART_Transmit_DMA(&huart3, (uint8_t *)ack, n);   // 不卡中断

//            }
//            idx = 0;
//        }
//        else
//        {
//            if (idx < 31) cmd[idx++] = rx_byte;
//        }
//        HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
//    }
//}

///* 绑定 PID 地址 */
//void vofa_init(float *p, float *i, float *d ,float *v,float *f)
//{
//    kp = p; ki = i; kd = d; tv = v; ff = f;
//    static uint8_t rx;
//    HAL_UART_Receive_IT(&huart3, &rx, 1);
//}
