
#include "LIDAR.h"
#include "myHal.h"

#ifndef TEST
    #define STATIC static
#else
    #define STATIC
#endif

STATIC LIDAR_Data_t lidarData;

Return_Status_t LIDAR_GetDistance(uint16_t *distance)
{ 
    uint8_t byte;
    uint32_t numFrames = 0;

    if(distance == NULL)
        return STATUS_FAIL;

    while(myHal_GetUARTByte(LIDAR_BUFFER, &byte))
    {
        if(LIDARParser_AddByte(&lidarData, byte) == PARSER_DATA_FRAME_READY)
        {
            numFrames++;
            if(lidarData.amps < 100 )
            {
                if(numFrames >= 1)
                    continue;
                else
                    numFrames = 1;
            }
        } 
            
    }

    if(lidarData.amps < 100 && numFrames == 1)
        return STATUS_INVALID_DATA;

    if(numFrames == 0)
        return STATUS_NO_DATA;

    *distance = lidarData.dist; 
    
    return STATUS_OK;
} 