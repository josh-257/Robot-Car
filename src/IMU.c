#include "IMU.h"
#include "myHal.h"
#include <stddef.h>

Return_Status_t IMU_GetLastValidFrame(IMU_Data_t *lastValidFrame);

Return_Status_t IMU_GetAngle(float *angle)
{
    IMU_Data_t lastValidFrame;

    if(angle == NULL)
        return STATUS_FAIL;

    Return_Status_t status = IMU_GetLastValidFrame(&lastValidFrame);

    
    if(status == STATUS_OK)
        *angle = (lastValidFrame.yaw / 32768.0) * 180.0;

    return status;
}

Return_Status_t IMU_GetLastValidFrame(IMU_Data_t *lastValidFrame)
{
    IMU_Data_t currentFrame;
    uint8_t byte;
    bool newData = false;

    while(myHal_GetUARTByte(IMU_BUFFER, &byte))
    {
        if(IMUParser_AddByte(&currentFrame, byte) == PARSER_DATA_FRAME_READY)
        {
            *lastValidFrame = currentFrame;
            newData = true;
        }
    }

    if(!newData)
        return STATUS_NO_DATA;

    return STATUS_OK;
}
