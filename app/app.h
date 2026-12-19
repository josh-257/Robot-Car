#ifndef APP_H
#define APP_H

#include "myHal.h"
#include "LIDARParser.h"
#include "IMUParser.h"
#include "IMU.h"
#include "LIDAR.h"
#include "car.h"
#include <stdio.h>

#define DELAY_15_MS 15U
#define MIN_DISTANCE 50U

typedef enum {DRIVE, SPIN, FAULT} carState;

void app_Init(void);
void app_Exec(void);

#endif // APP_H
