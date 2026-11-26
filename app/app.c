#include "app.h"
#include <stdio.h>
#include <stdbool.h>
LIDAR_Data_t lidarData;

void app_Init(void)
{
    myHal_Init();
}

void app_Exec(void)
{
    uint32_t start = 0;
    
    if(myHal_GetTick() - start >= 500U) //50ms for testing purposes
    {
        uint8_t byte;
        bool retval;
        start = myHal_GetTick();
        while(retval = myHal_GetUARTByte(LIDAR_BUFFER, &byte))
        {
            if(LIDARParser_AddByte(&lidarData, byte) == PARSER_DATA_FRAME_READY)
            {
                printf("LIDAR distance: %d\n", lidarData.dist);
            }  
        }
    }
}
