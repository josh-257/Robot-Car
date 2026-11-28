#include "myHal.h"
#include "stm32f4xx_hal.h"
#include "usart.h"

struct Circular_Buffer LIDAR;
Item LidarBuff[LIDAR_BUFF_SIZE];
volatile uint8_t rxdata;

void myHal_Init(void)
{
  CircularBuffer_Init(&LIDAR, LidarBuff, LIDAR_BUFF_SIZE);
  HAL_UART_Receive_IT(&huart2, (uint8_t*)&rxdata, 1);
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
  return false;
}


//Uart global interrupt recieve call back
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if(huart->Instance == USART2)
  {
    CircularBuffer_Put(&LIDAR, rxdata);
  }
  HAL_UART_Receive_IT(&huart2, (uint8_t*)&rxdata, 1);
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
  HAL_UART_Receive_IT(&huart2, (uint8_t*)&rxdata, 1);
}
