
#ifdef TEST

#include "unity.h"
#include "Defs.h"
#include "LIDAR.h"
#include "mock_LIDARParser.h"
#include "mock_myHal.h"

LIDAR_Data_t lidarDataTest, lidarDataTest2;


void setUp(void)
{
    lidarDataTest.amps = 0;
    lidarDataTest.dist = 0;
    lidarDataTest.temp = 0;
}

void tearDown(void)
{

}

void test_LIDAR_GetDistance_ShouldHandleNullDistanceParameter(void)
{
    uint16_t *distance = NULL;
    TEST_ASSERT_EQUAL(STATUS_FAIL, LIDAR_GetDistance(distance));
}

void test_LIDAR_GetDistance_ShouldSetDistanceToLastReadingWithNoNewReadings(void)
{
    uint16_t distance = 50;
    //Return false to indicate no incoming bytes
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_NO_DATA, LIDAR_GetDistance(&distance));
    TEST_ASSERT_EQUAL(50, distance);
}

void test_LIDAR_GetDistance_ShouldUpdateDistanceParamWithValidIncomingData(void)
{
    uint16_t distance = 50;
    lidarDataTest.dist = 70;
    lidarDataTest.amps = 200;
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_OK, LIDAR_GetDistance(&distance));
    TEST_ASSERT_EQUAL(70, distance);
}

void test_LIDAR_GetDistance_ShouldNotUpdateDistanceParamIfInvalidAmpVal(void)
{
    uint16_t distance = 50;
    lidarDataTest.dist = 70;
    //Under minimum amp threshold of 100
    lidarDataTest.amps = 10;
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    TEST_ASSERT_EQUAL(STATUS_INVALID_DATA, LIDAR_GetDistance(&distance));
    TEST_ASSERT_EQUAL(50, distance);
}

void test_LIDAR_GetDistance_ShouldUpdateDistanceParamWithMostRecentDistanceMeasurement(void)
{
    uint16_t distance = 50;
    lidarDataTest.dist = 70;
    lidarDataTest.amps = 200;

    lidarDataTest2.dist = 100;
    lidarDataTest2.amps = 300;

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest2);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);

    TEST_ASSERT_EQUAL(STATUS_OK, LIDAR_GetDistance(&distance));
    TEST_ASSERT_EQUAL(100, distance);
}

void test_LIDAR_GetDistance_ShouldHandleValidAndInvalidDataFramesUpdatingWithMostRecentValidFrame(void)
{
    uint16_t distance = 50;
    lidarDataTest.dist = 70;
    lidarDataTest.amps = 200;

    lidarDataTest2.dist = 100;
    lidarDataTest2.amps = 300;

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_CHECKSUM_ERROR);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);

    TEST_ASSERT_EQUAL(STATUS_OK, LIDAR_GetDistance(&distance));
    TEST_ASSERT_EQUAL(70, distance);
}

void test_LIDAR_GetDistance_ShouldUpdateDistanceWithMostRecentValidAmpReading(void)
{
    uint16_t distance = 50;
    lidarDataTest.dist = 70;
    lidarDataTest.amps = 200;

    lidarDataTest2.dist = 100;
    lidarDataTest2.amps = 20;

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);

    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    LIDARParser_AddByte_ReturnThruPtr_msg(&lidarDataTest2);

    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);

    TEST_ASSERT_EQUAL(STATUS_OK, LIDAR_GetDistance(&distance));
    TEST_ASSERT_EQUAL(70, distance);
}

#endif // TEST
