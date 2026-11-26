#include "app.h"
#include <stdio.h>

LIDAR_Data_t lidarData;

void app_Init(void)
{
    myHal_Init();
}

void app_Exec(void)
{
    uint32_t start;
    
    if(myHal_GetTick() - start >= 5U)
    {
        uint8_t byte;
        start = myHal_GetTick();
        while(myHal_GetUARTByte(LIDAR, &byte))
        {
            if(LIDARParser_AddByte(&lidarData, byte) == PARSER_DATA_FRAME_READY)
            {
                printf("LIDAR distance: %d\n", lidarData.dist);
            }  
        }
    }
}