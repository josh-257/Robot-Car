
#ifdef TEST

#include "unity.h"
#include "mock_myHal.h"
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

#endif // TEST
