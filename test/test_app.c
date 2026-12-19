
#ifdef TEST

#include "unity.h"
#include "mock_myHal.h"
#include "mock_LIDAR.h"
#include "mock_car.h"
#include "Defs.h"
#include "app.h"

extern carState state;
extern uint32_t lastDistCheck;
int16_t testDistance;

void setUp(void)
{
    myHal_Init_Ignore();
    app_Init();
    testDistance = 100;
    myHal_GetTick_IgnoreAndReturn(DELAY_15_MS);
}

void tearDown(void)
{

}

void test_app_Init_Should_Initialise_All_Sub_systems(void)
{
    myHal_Init_StopIgnore();
    myHal_Init_Expect();
    app_Init();

    TEST_ASSERT_EQUAL(DRIVE, state);
    TEST_ASSERT_EQUAL(0, lastDistCheck);
}

void test_app_Exec_Should_Check_For_LIDAR_Dist_Every_15_ms(void)
{
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    app_Exec();

    app_Init();
    myHal_GetTick_IgnoreAndReturn(14);
    Car_Drive_Expect();
    app_Exec();

    app_Init();
    myHal_GetTick_IgnoreAndReturn(16);
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);;
    app_Exec();

    myHal_GetTick_IgnoreAndReturn(31);
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);;
    app_Exec();

    myHal_GetTick_IgnoreAndReturn(~0);
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    app_Exec();

}

void test_app_Exec_Should_Stop_Car_If_No_Distance_Received(void)
{
    uint16_t dist = 49;
    Car_Drive_Expect();
    myHal_GetTick_IgnoreAndReturn(DELAY_15_MS);
    
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_NO_DATA);
    Car_Stop_Expect();

    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);

    Car_Stop_Expect();
    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);
}

void test_app_Exec_Should_Switch_FAULT_State_If_Invalid_Distance_Received(void)
{
    uint16_t dist = 49;
    Car_Drive_Expect();
    myHal_GetTick_IgnoreAndReturn(DELAY_15_MS);
    
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_INVALID_DATA);
    Car_Stop_Expect();

    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);

    Car_Stop_Expect();
    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);
}

void test_app_Exec_Should_Stop_Car_And_Switch_State_SPIN_If_Dist_Less_Than_50cm(void)
{
    uint16_t dist = 49;
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    LIDAR_GetDistance_ReturnThruPtr_distance(&dist);
    
    app_Exec();
    TEST_ASSERT_EQUAL(SPIN, state);

    dist = 50;
    app_Init();
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    LIDAR_GetDistance_ReturnThruPtr_distance(&dist);
    
    app_Exec();
    TEST_ASSERT_EQUAL(DRIVE, state);   

    dist = 0xffff;
    app_Init();
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    LIDAR_GetDistance_ReturnThruPtr_distance(&dist);
    
    app_Exec();
    TEST_ASSERT_EQUAL(DRIVE, state);  
}

void test_app_Exec_Should_Find_Longest_Path(void)
{
    state = SPIN;
    float testAngle = 180;

    Car_Stop_Expect();
    Car_FindAngleOfLongestPath_ExpectAndReturn(testAngle);
    Car_TurnToAngle_Expect(testAngle);
    
    app_Exec();
    TEST_ASSERT_EQUAL(DRIVE, state);
}

void test_app_Exec_Handles_Invalid_State(void)
{
    state = 0xFF;
    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);

    Car_Stop_Expect();
    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);

    state = -200;
    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);

    Car_Stop_Expect();
    app_Exec();
    TEST_ASSERT_EQUAL(FAULT, state);
}

void test_app_Exec_Should_Poll_When_Tick_Counter_Wraps(void)
{
    lastDistCheck = 0xFFFFFFF8U;
    //15 ms after the last poll
    myHal_GetTick_IgnoreAndReturn(7U); 
    Car_Drive_Expect();
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    app_Exec();
}
#endif // TEST
