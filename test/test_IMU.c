
#ifdef TEST

#include "unity.h"
#include "Defs.h"
#include "IMU.h"
#include "mock_IMUParser.h"
#include "mock_myHal.h"

IMU_Data_t IMUDataTest, IMUDataTest2;


void setUp(void)
{
}

void tearDown(void)
{

}

void test_IMU_GetAngle_ShouldHandleNullParameter(void)
{
    uint16_t *angle = NULL;
    TEST_ASSERT_EQUAL(STATUS_FAIL, IMU_GetAngle(angle));
}

void test_IMU_GetAngle_ShouldSetAngleToLastReadingWithNoNewReadings(void)
{
    uint16_t angle = 50;
    //Return false to indicate no incoming bytes
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_NO_DATA, IMU_GetAngle(&angle));
    TEST_ASSERT_EQUAL(50, angle);
}

void test_IMU_GetAngle_ShouldUpdateAngleParamWithValidIncomingData(void)
{
    uint16_t angle = 50;
    IMUDataTest.yaw = 70;
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    IMUParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    IMUParser_AddByte_ReturnThruPtr_msg(&IMUDataTest);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_OK, IMU_GetAngle(&angle));
    TEST_ASSERT_EQUAL(70, angle);
}

void test_IMU_GetAngle_ShouldUpdateAngleParamWithMostRecentYawMeasurement(void)
{
    uint16_t angle = 50;
    IMUDataTest.yaw = 70;
    
    IMUDataTest2.yaw = 100;

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    IMUParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    IMUParser_AddByte_ReturnThruPtr_msg(&IMUDataTest);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    IMUParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    IMUParser_AddByte_ReturnThruPtr_msg(&IMUDataTest2);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);

    TEST_ASSERT_EQUAL(STATUS_OK, IMU_GetAngle(&angle));
    TEST_ASSERT_EQUAL(100, angle);
}

void test_LIDAR_GetDistance_ShouldHandleValidAndInvalidDataFramesUpdatingWithMostRecentValidFrame(void)
{
    uint16_t angle = 50;
    IMUDataTest.yaw = 70;
    
    IMUDataTest2.yaw = 100;

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    IMUParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    IMUParser_AddByte_ReturnThruPtr_msg(&IMUDataTest);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    IMUParser_AddByte_ExpectAnyArgsAndReturn(PARSER_CHECKSUM_ERROR);
    IMUParser_AddByte_ReturnThruPtr_msg(&IMUDataTest2);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);

    TEST_ASSERT_EQUAL(STATUS_OK, IMU_GetAngle(&angle));
    TEST_ASSERT_EQUAL(70, angle);
}

// void test_LIDAR_GetDistance_ShouldUpdateDistanceWithMostRecentValidAmpReading(void)
// {
//     uint16_t distance = 50;
//     lidarDataTest.dist = 70;
//     lidarDataTest.amps = 200;

//     lidarDataTest2.dist = 100;
//     lidarDataTest2.amps = 20;

//     myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

//     LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
//     LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest);

//     myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

//     LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
//     LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest2);

//     myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);

//     TEST_ASSERT_EQUAL(STATUS_OK, LIDAR_GetDistance(&distance));
//     TEST_ASSERT_EQUAL(70, distance);
// }

#endif // TEST
