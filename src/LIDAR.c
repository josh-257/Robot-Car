#include "LIDAR.h"
#include "myHal.h"

#define LIDAR_MIN_AMP_READING 100

static Return_Status_t getLastValidFrame(LIDAR_Data_t *lastValidFrame);

Return_Status_t LIDAR_GetDistance(uint16_t *distance)
{ 
    LIDAR_Data_t lastValidFrame;

    if(distance == NULL)
        return STATUS_FAIL;

    Return_Status_t status = getLastValidFrame(&lastValidFrame);

    if(status == STATUS_OK)
        *distance = lastValidFrame.dist;

    return status;
} 

static Return_Status_t getLastValidFrame(LIDAR_Data_t *lastValidFrame)
{
    uint8_t byte;
    LIDAR_Data_t currentFrame;
    bool newFrame = false, validFrame = false;

    while(myHal_GetUARTByte(LIDAR_BUFFER, &byte))
    {
        if(LIDARParser_AddByte(&currentFrame, byte) == PARSER_DATA_FRAME_READY)
        {
            newFrame = true;
            if(currentFrame.amps > LIDAR_MIN_AMP_READING)
            {
                *lastValidFrame = currentFrame;
                validFrame = true;
            }
        }     
    }

    if(!newFrame)
        return STATUS_NO_DATA;

    if(!validFrame)
        return STATUS_INVALID_DATA;

    return STATUS_OK;
}
