
#ifdef TEST

#include "unity.h"
#include "mock_myHal.h"
#include "mock_LIDARParser.h"
#include "mock_IMUParser.h"
#include "ParserDefs.h"
#include "app.h"

void setUp(void)
{
    myHal_GetUARTByte_IgnoreAndReturn(false);
    
    // Ignore all parsers by default so adding new ones doesn't break old tests
    LIDARParser_AddByte_IgnoreAndReturn(PARSER_IN_PROGRESS);
    IMUParser_AddByte_IgnoreAndReturn(PARSER_IN_PROGRESS);   
}

void tearDown(void)
{
}

void test_app_Init_Should_Initialise_All_Sub_systems(void)
{
    myHal_Init_Expect();
    app_Init();
}

void test_app_Exec_Should_Check_For_LIDAR_Data_Every_Five_ms(void)
{

    myHal_GetTick_ExpectAndReturn(5);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    myHal_GetUARTByte_IgnoreAndReturn(false);
    LIDARParser_AddByte_ExpectAnyArgsAndReturn(PARSER_DATA_FRAME_READY);
    
    app_Exec();
}

void test_app_Exec_Should_Not_Check_For_LIDAR_Data_Under_5ms(void)
{

    myHal_GetTick_ExpectAndReturn(3);

    app_Exec();
}

void test_app_Exec_Should_Check_For_IMU_Data_Every_100ms(void)
{
    myHal_GetTick_ExpectAndReturn(100);
    myHal_GetUARTByte_ExpectAnyArgsAndReturn(true);
    app_Exec();
}

#endif // TEST
