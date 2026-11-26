
#ifndef MYHAL_H
#define MYHAL_H

#include "CircularBuffer.h"
#include "stm32f4xx_hal.h"
#include "usart.h"
#include <stdint.h>
#include <stdbool.h>

#define LIDAR_BUFF_SIZE 256

typedef enum _Buffer_Type_t {LIDAR_BUFFER, IMU_BUFFER} Buffer_Type_t;

void myHal_Init(void);
uint32_t myHal_GetTick(void);
bool myHal_GetUARTByte(Buffer_Type_t buffer, Item *byte);

#endif // MYHAL_H
