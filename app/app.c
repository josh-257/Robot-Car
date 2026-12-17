#include "app.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#define DELAY_2s 2000U
#define DELAY_1s 1000U



void app_Init(void)
{
    myHal_Init();
    printf("Starting...\n");
}

void app_Exec(void)
{
  float angle;
  uint16_t dist;
  static uint32_t lastPrintIMU, lastPrintLI;
  //Create delay for both imu and lidar and print both data values
  if(myHal_GetTick() - lastPrintIMU >= DELAY_2s)
  {
    lastPrintIMU = myHal_GetTick();
    IMU_GetAngle(&angle);
    printf("angle: %f\n", angle);
  }

  if(myHal_GetTick() - lastPrintLI >= DELAY_1s)
  {
    lastPrintLI = myHal_GetTick();
    LIDAR_GetDistance(&dist);
    printf("distance: %d\n", dist);
  }

}
