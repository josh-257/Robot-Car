
#ifdef TEST

#include "unity.h"
#include "mock_myHal.h"
#include "mock_LIDARParser.h"
#include "app.h"

void setUp(void)
{
}

void tearDown(void)
{
}

void test_app_Init_Should_Initialise_All_Sub_systems(void)
{
    myHal_Init_Expect();
    app_Init();
}

void test_app_Exec_Should_Retrieve_LIDAR_Data_Every_Five_ms(void)
{

    myHal_GetTick_ExpectAndReturn(5);
    myHal_GetTick_ExpectAndReturn(0);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(false);
    
    
    

    app_Exec();
}

void test_app_Exec_Should_Not_Retrieve_LIDAR_Data_Under_5ms(void)
{

    myHal_GetTick_ExpectAndReturn(3);

    app_Exec();
}

#endif // TEST
