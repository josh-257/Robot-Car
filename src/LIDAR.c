
#include "LIDAR.h"
#include "myHal.h"

LIDAR_Data_t lidarData;

Return_Status_t LIDAR_GetDistance(uint16_t *distance)
{ 
    uint8_t byte;
    while(myHal_GetUARTByte(LIDAR_BUFFER, &byte))
    {
        LIDARParser_AddByte(&lidarData, byte);
    }
    *distance = lidarData.dist; 
    if(lidarData.amps < 100)
        return STATUS_FAIL;
    
    return STATUS_OK;
}