
#ifdef TEST

#include "unity.h"
#include "CircularBuffer.h"

#define DIMENSION_OF(a) (sizeof(a)/sizeof(a[0]))
#define TEST_BUFF_LEN 100 + 1

struct Circular_Buffer cBuffTest;
Item buffer[TEST_BUFF_LEN];

void setUp(void)
{
    CircularBuffer_Init(&cBuffTest, buffer, TEST_BUFF_LEN);
}

void tearDown(void)
{
}

static void advance_indices(int offset)
{
    Item out;
    for (int i = 0; i < offset; i++)
    {
        CircularBuffer_Put(&cBuffTest, 0);
        CircularBuffer_Get(&cBuffTest, &out);
    }
}

void test_CircularBuffer_AllSetToZero(void)
{
    TEST_ASSERT_EQUAL(0, getHead(&cBuffTest));
    TEST_ASSERT_EQUAL(0, getTail(&cBuffTest));
    for(int i = 0; i < TEST_BUFF_LEN; i++)
    {
        TEST_ASSERT_EQUAL(0, cBuffTest.buffer[i]);
    }
}

void test_CircularBuffer_PutOneByte(void)
{
    TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, 'A'));
    Item *buffer = getBuff(&cBuffTest);
    TEST_ASSERT_EQUAL('A', buffer[getHead(&cBuffTest)]);
}

void test_CircularBuffer_GetOneByte(void)
{
    Item data_read;
    TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, 'A'));
    TEST_ASSERT_TRUE(CircularBuffer_Get(&cBuffTest, &data_read));
    TEST_ASSERT_EQUAL('A', data_read);
}

void test_CircularBuffer_PutAndGetMultipleBytes(void)
{
    Item data_read[12];
    Item msg[12] = {'h', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd', '\0'};
    for(int i = 0; i < 12; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, msg[i]));
    }
    for(int i = 0; i < 12; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Get(&cBuffTest, &data_read[i]));
    }
    TEST_ASSERT_EQUAL_UINT8_ARRAY(msg, data_read, 12);
}

void test_CircularBuffer_IsEmpty(void)
{
    TEST_ASSERT_TRUE(CircularBuffer_IsEmpty(&cBuffTest));
    CircularBuffer_Put(&cBuffTest, 1);
    TEST_ASSERT_FALSE(CircularBuffer_IsEmpty(&cBuffTest));
}

void test_CircularBuffer_IsFull(void)
{
    TEST_ASSERT_FALSE(CircularBuffer_IsFull(&cBuffTest));
    for(int i = 0; i < TEST_BUFF_LEN-1; i++)
    {
        CircularBuffer_Put(&cBuffTest, 1);
    }
    TEST_ASSERT_TRUE(CircularBuffer_IsFull(&cBuffTest));
}

void test_CircularBuffer_PutReturnsFalseIfBufferFull(void)
{
    for(int i = 0; i < TEST_BUFF_LEN-1; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, 1));
    }
    TEST_ASSERT_FALSE(CircularBuffer_Put(&cBuffTest, 1));
}

void test_CircularBuffer_GetReturnsFalseIfBufferEmpty(void)
{
    Item dummy;
    TEST_ASSERT_FALSE(CircularBuffer_Get(&cBuffTest, &dummy));
}

void test_CircularBuffer_HeadAndTailIndexesWrapToZero(void)
{
    Item dummy;
    for(int i = 0; i < TEST_BUFF_LEN; i++)
    {
        CircularBuffer_Put(&cBuffTest, 1);
        CircularBuffer_Get(&cBuffTest, &dummy);
    }
    TEST_ASSERT_EQUAL(0, getHead(&cBuffTest));
    TEST_ASSERT_EQUAL(0, getTail(&cBuffTest));
}

void test_CircularBuffer_WrapAroundPreservesDataOrder(void)
{
    Item out;
    
    for (int i = 0; i < TEST_BUFF_LEN - 1; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, i));
    }

    for (int i = 0; i < TEST_BUFF_LEN / 2; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Get(&cBuffTest, &out));
        TEST_ASSERT_EQUAL_UINT8(i, out);
    }
    for (int i = 0; i < TEST_BUFF_LEN / 2; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, 100 + i));
    }
    
    for (int i = TEST_BUFF_LEN / 2; i < TEST_BUFF_LEN - 1; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Get(&cBuffTest, &out));
        TEST_ASSERT_EQUAL_UINT8(i, out);
    }
    for (int i = 0; i < TEST_BUFF_LEN / 2; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Get(&cBuffTest, &out));
        TEST_ASSERT_EQUAL_UINT8(100 + i, out);
    }
    TEST_ASSERT_TRUE(CircularBuffer_IsEmpty(&cBuffTest));
}

void test_CircularBuffer_ReturnTrueIfBufferHalfFull(void)
{
    TEST_ASSERT_FALSE(CircularBuffer_IsHalfFull(&cBuffTest));
    Item out;
    for (int i = 0; i < TEST_BUFF_LEN / 2; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, i));
        
    }
    TEST_ASSERT_TRUE(CircularBuffer_IsHalfFull(&cBuffTest));
    for (int i = 0; i < TEST_BUFF_LEN / 2; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Get(&cBuffTest, &out));
        TEST_ASSERT_EQUAL_UINT8(i, out);
    }
    TEST_ASSERT_FALSE(CircularBuffer_IsHalfFull(&cBuffTest));
    for (int i = 0; i < TEST_BUFF_LEN-1; i++)
    {
        TEST_ASSERT_TRUE(CircularBuffer_Put(&cBuffTest, i));
        
    }
    TEST_ASSERT_TRUE(CircularBuffer_IsFull(&cBuffTest));
    TEST_ASSERT_TRUE(CircularBuffer_IsHalfFull(&cBuffTest));

}



// void test_CircularBuffer_HalfFullBoundaryAtEveryOffset(void)
// {
//     for (int offset = 0; offset < TEST_BUFF_LEN; offset++)
//     {

//         CircularBuffer_Init(&cBuffTest, buffer, TEST_BUFF_LEN);
//         advance_indices(offset);
        
//         for (int i = 0; i < TEST_BUFF_LEN / 2 - 1; i++)
//             CircularBuffer_Put(&cBuffTest, i);
//         TEST_ASSERT_FALSE_MESSAGE(CircularBuffer_IsHalfFull(&cBuffTest), "Fail: one below half");

//         CircularBuffer_Put(&cBuffTest, 0);
//         TEST_ASSERT_TRUE_MESSAGE(CircularBuffer_IsHalfFull(&cBuffTest), "Fail: exactly half");
//     }
// }

void test_CircularBuffer_ClearBuffer(void)
{
    for(int i = 0; i < TEST_BUFF_LEN-1; i++)
    {
        CircularBuffer_Put(&cBuffTest, 1);
    }
    TEST_ASSERT_FALSE(CircularBuffer_IsEmpty(&cBuffTest));
    CircularBuffer_Clear(&cBuffTest);
    TEST_ASSERT_TRUE(CircularBuffer_IsEmpty(&cBuffTest));
}

void test_CircularBuffer_FindMeanGivesCorrectAvg(void)
{
    uint16_t a[] = {98, 101, 99, 100, 102, 100, 99, 101};   // mean 100
    uint16_t avg;
    for(size_t i = 0; i < DIMENSION_OF(a); i++)
    {
        CircularBuffer_Put(&cBuffTest, a[i]);
    }
    TEST_ASSERT_TRUE(CircularBuffer_FindMean(&cBuffTest, &avg));
    TEST_ASSERT_EQUAL(100, avg);
    CircularBuffer_Clear(&cBuffTest);

    TEST_ASSERT_FALSE(CircularBuffer_FindMean(&cBuffTest, &avg));
}


#endif // TEST
