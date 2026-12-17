#include "app.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define DELAY_2s 2000U
#define DELAY_5ms 5U

uint32_t lastDistCheck;

void app_Init(void)
{
  lastDistCheck = 0;
  myHal_Init();
}

void app_Exec(void)
{
  uint16_t dist;
  
  Car_Drive();
  if(myHal_GetTick() - lastDistCheck >= DELAY_5ms)
  {
    lastDistCheck = myHal_GetTick();
    Return_Status_t status = LIDAR_GetDistance(&dist);
    if((status == STATUS_NO_DATA) || (status == STATUS_INVALID_DATA))
      Car_Stop();
  }

}
