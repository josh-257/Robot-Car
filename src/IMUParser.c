
#include "IMUParser.h"
#include <stdio.h>

#ifndef TEST
#define STATIC static
#else
#define STATIC
#endif

STATIC Parser_State_t Parserstate = PARSER_LOOKING_FOR_START;
STATIC uint8_t dataIndex;
STATIC uint8_t checkSum;
STATIC uint8_t parserBuffer[MAX_DATA_LEN];

void SplitMessage(IMU_Data_t *msg);

Parser_Return_Status_t IMUParser_AddByte(IMU_Data_t *msg, uint8_t NewByte)
{
    switch(Parserstate)
    {
        case PARSER_LOOKING_FOR_START:
            checkSum += NewByte;
            if(NewByte == RX_DATA_HEAD_BYTE)
                Parserstate = PARSER_LOOKING_FOR_DATA_TYPE;
            else
                IMUParser_Reset();
            break;
        case PARSER_LOOKING_FOR_DATA_TYPE:
            checkSum += NewByte;
            if(NewByte == RX_DATA_TYPE_ANGULAR)
                Parserstate = PARSER_LOOKING_FOR_DATA;
            else    
                IMUParser_Reset();
            break;
        case PARSER_LOOKING_FOR_DATA:
            parserBuffer[dataIndex++] = NewByte;
            checkSum += NewByte;
            if(dataIndex >= MAX_DATA_LEN)
                Parserstate = PARSER_LOOKING_FOR_CHECKSUM;
            break;
        case PARSER_LOOKING_FOR_CHECKSUM:
            Parser_Return_Status_t status = PARSER_CHECKSUM_ERROR;
            if(NewByte == checkSum)
            {
                SplitMessage(msg);
                status = PARSER_DATA_FRAME_READY;
            }
            IMUParser_Reset();
            return status;
    }
    return PARSER_IN_PROGRESS;
}

void IMUParser_Reset(void)
{
    checkSum = 0;
    dataIndex = 0;
    Parserstate = PARSER_LOOKING_FOR_START;
}

void SplitMessage(IMU_Data_t *msg)
{
    msg->roll = parserBuffer[ROLL_LOW_INDEX] | (parserBuffer[ROLL_HIGH_INDEX] << 8);
    msg->pitch = parserBuffer[PITCH_LOW_INDEX] | (parserBuffer[PITCH_HIGH_INDEX] << 8);
    msg->yaw = parserBuffer[YAW_LOW_INDEX] | (parserBuffer[YAW_HIGH_INDEX] << 8);
}