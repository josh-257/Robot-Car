
#ifndef IMUPARSER_H
#define IMUPARSER_H

#include <stdint.h>
#include "Defs.h"

#define RX_DATA_HEAD_BYTE 0x55
#define RX_DATA_TYPE_ANGULAR 0x53
#define MAX_DATA_LEN 8

enum IMU_DATA_TYPE_INDEX{
    ROLL_LOW_INDEX,
    ROLL_HIGH_INDEX,
    PITCH_LOW_INDEX,
    PITCH_HIGH_INDEX,
    YAW_LOW_INDEX,
    YAW_HIGH_INDEX,
};

//Only using angular data from the IMU for my project
typedef struct{
    uint16_t roll;
    uint16_t pitch;
    uint16_t yaw;
}IMU_Data_t;

Parser_Return_Status_t IMUParser_AddByte(IMU_Data_t *msg, uint8_t NewByte);
void IMUParser_Reset(void);

#endif // IMUPARSER_H
