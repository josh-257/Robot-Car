#include "app.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

LIDAR_Data_t lidarData;
IMU_Data_t  imuData;

static void Poll_LIDAR(void);

void app_Init(void)
{
    myHal_Init();
}

void app_Exec(void)
{
    static uint32_t LIDARTimeStamp = 0, IMUTimeStamp = 0;
    uint32_t currentTime = myHal_GetTick();
    
    if(currentTime - LIDARTimeStamp >= 500U) //50ms for testing purposes
    {
        LIDARTimeStamp = currentTime;
        Poll_LIDAR();
    }

    if(currentTime - IMUTimeStamp >= 100U)
    {
        IMUTimeStamp = currentTime;
        uint8_t byte;
        while(myHal_GetUARTByte(IMU_BUFFER, &byte))
        {
            if(IMUParser_AddByte(&imuData, byte) == PARSER_DATA_FRAME_READY)
            {
                
            }  
        } 
    }
}

static void Poll_LIDAR(void)
{ 
    uint8_t byte;
    while(myHal_GetUARTByte(LIDAR_BUFFER, &byte))
    {
        if(LIDARParser_AddByte(&lidarData, byte) == PARSER_DATA_FRAME_READY)
        {
            printf("LIDAR distance: %d\n", lidarData.dist);
        }  
    } 
}