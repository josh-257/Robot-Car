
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
    float *angle = NULL;
    TEST_ASSERT_EQUAL(STATUS_FAIL, IMU_GetAngle(angle));
}

void test_IMU_GetAngle_ShouldSetAngleToLastReadingWithNoNewReadings(void)
{
    float angle = 50;
    //Return false to indicate no incoming bytes
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_NO_DATA, IMU_GetAngle(&angle));
    TEST_ASSERT_EQUAL(50, angle);
}

void test_IMU_GetAngle_ShouldUpdateAngleParamWithValidIncomingData(void)
{
    float angle = 50;
    IMUDataTest.yaw = 70;
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    IMUParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    IMUParser_AddByte_ReturnThruPtr_msg(&IMUDataTest);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_OK, IMU_GetAngle(&angle));
    TEST_ASSERT_EQUAL_FLOAT((70 / 32768.0) * 180.0, angle);
}

void test_IMU_GetAngle_ShouldUpdateAngleParamWithMostRecentYawMeasurement(void)
{
    float angle = 50;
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
    TEST_ASSERT_EQUAL_FLOAT((100 / 32768.0) * 180.0, angle);
}

void test_LIDAR_GetDistance_ShouldHandleValidAndInvalidDataFramesUpdatingWithMostRecentValidFrame(void)
{
    float angle = 50;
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
    TEST_ASSERT_EQUAL_FLOAT((70 / 32768.0) * 180.0, angle);
}

#endif // TEST
