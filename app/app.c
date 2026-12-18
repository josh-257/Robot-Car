#include "app.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef TEST
#define CAR_HALT
#else
#define CAR_HALT while(1){}
#endif



uint32_t lastDistCheck;
carState state;

void app_Init(void)
{
  lastDistCheck = 0;
  state = DRIVE;
  myHal_Init();
}

void app_Exec(void)
{
  uint16_t dist = 100;
  float angle = 0;
  switch (state)
  {
  case DRIVE:
    Car_Drive();
    if(myHal_GetTick() - lastDistCheck >= DELAY_15_MS)
    {
      lastDistCheck = myHal_GetTick();
      Return_Status_t status = LIDAR_GetDistance(&dist);
      if((status == STATUS_NO_DATA) || (status == STATUS_INVALID_DATA))
      {
        Car_Stop();
        state = FAULT;
        break;
      }
        
      if(dist < MIN_DISTANCE) state = SPIN;
    }
    break;  
  case SPIN:
    Car_Stop();
    angle = Car_FindAngleOfLongestPath();
    Car_TurnToAngle(angle);
    state = DRIVE;
    break;
  case FAULT:
    Car_Stop();
    break;
  default:
    state = FAULT;
    break;
  }
  

}
