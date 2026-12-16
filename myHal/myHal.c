#include "myHal.h"
#include "stm32f4xx_hal.h"
#include "usart.h"

struct Circular_Buffer LIDAR, IMU;
Item LidarBuff[LIDAR_BUFF_SIZE];
Item ImuBuff[IMU_BUFF_SIZE];

volatile uint8_t rxdataLIDAR, rxdataIMU;

void myHal_Init(void)
{
  CircularBuffer_Init(&LIDAR, LidarBuff, LIDAR_BUFF_SIZE);
  CircularBuffer_Init(&IMU, ImuBuff, IMU_BUFF_SIZE);
  HAL_UART_Receive_IT(&huart2, (uint8_t*)&rxdataLIDAR, 1);
  HAL_UART_Receive_IT(&huart3, (uint8_t*)&rxdataIMU, 1);
}

uint32_t myHal_GetTick(void)
{
    return HAL_GetTick();
}

bool myHal_GetUARTByte(Buffer_Type_t buffer, uint8_t *byte)
{
  if(buffer == LIDAR_BUFFER)
  {
    return CircularBuffer_Get(&LIDAR, byte);
  }
  else if(buffer == IMU_BUFFER)
  {
    return CircularBuffer_Get(&IMU, byte);
  }
  return false;
}

//Uart global interrupt recieve call back
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART2)
  {
    CircularBuffer_Put(&LIDAR, rxdataLIDAR);
    HAL_UART_Receive_IT(&huart2, (uint8_t*)&rxdataLIDAR, 1);
  }
  else if(huart->Instance == USART3)
  {
    CircularBuffer_Put(&IMU, rxdataIMU);
    HAL_UART_Receive_IT(&huart3, (uint8_t*)&rxdataIMU, 1);
  }

}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART2)
  {
    HAL_UART_Receive_IT(&huart2, (uint8_t*)&rxdataLIDAR, 1);
  }
  else if(huart->Instance == USART3)
  {
    HAL_UART_Receive_IT(&huart3, (uint8_t*)&rxdataIMU, 1);
  }
}
