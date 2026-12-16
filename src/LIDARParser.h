
#ifndef LIDARPARSER_H
#define LIDARPARSER_H

#include <stdint.h>
#include "Defs.h"

#define RX_DATA_HEAD_BYTE 0x59
#define MAX_DATA_LEN 6

enum DATA_TYPE_INDEX{
    DIST_L_INDEX, 
    DIST_H_INDEX, 
    AMP_L_INDEX, 
    AMP_H_INDEX, 
    TEMP_L_INDEX, 
    TEMP_H_INDEX
};

typedef struct{
    uint16_t dist;
    uint16_t amps;
    uint16_t temp;
}LIDAR_Data_t;

Parser_Return_Status_t LIDARParser_AddByte(LIDAR_Data_t *msg, volatile uint8_t NewByte);
void LIDARParser_Reset(void);

#endif // LIDARPARSER_H
