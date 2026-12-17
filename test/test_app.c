
#ifdef TEST

#include "unity.h"
#include "mock_myHal.h"
#include "mock_LIDAR.h"
#include "mock_car.h"
#include "Defs.h"
#include "app.h"

void setUp(void)
{
    myHal_Init_Ignore();
    app_Init();
    
}

void tearDown(void)
{
}

void test_app_Init_Should_Initialise_All_Sub_systems(void)
{
    myHal_Init_StopIgnore();
    myHal_Init_Expect();
    app_Init();
}

void test_app_Exec_Should_Check_For_LIDAR_Dist_Every_Five_ms(void)
{
    Car_Drive_Expect();
    myHal_GetTick_ExpectAndReturn(5);
    myHal_GetTick_ExpectAndReturn(5);
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_OK);
    app_Exec();
}

void test_app_Exec_Should_Stop_Car_If_No_Distance_Received(void)
{
    Car_Drive_Expect();
    myHal_GetTick_ExpectAndReturn(5);
    myHal_GetTick_ExpectAndReturn(5);
    LIDAR_GetDistance_ExpectAnyArgsAndReturn(STATUS_NO_DATA);
    Car_Stop_Expect();

    app_Exec();
}



#endif // TEST
