
#ifdef TEST

#include "unity.h"
#include "Defs.h"
#include "IMUParser.h"


IMU_Data_t msgTest, expected;
extern Parser_State_t Parserstate;

void setUp(void)
{
}

void tearDown(void)
{
    IMUParser_Reset();

    expected.yaw = 0;
    expected.roll = 0;
    expected.pitch = 0;

    msgTest.yaw = 0;
    msgTest.roll = 0;
    msgTest.pitch = 0;
}

/* Feeds a whole frame byte by byte, returns parser status after feeding last byte */
static Parser_Return_Status_t sendMessage(uint8_t *msg, uint8_t len)
{
    int i;
    for (i = 0; i < len - 1; i++)
    {
        IMUParser_AddByte(&msgTest, msg[i]);
    }
    return IMUParser_AddByte(&msgTest, msg[i]);
}


void test_IMUParser_ResetsIfInvalidHeadByte(void)
{
    IMUParser_AddByte(&msgTest, RX_DATA_HEAD_BYTE);
    IMUParser_AddByte(&msgTest, 'Z');
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_START, Parserstate);

    IMUParser_AddByte(&msgTest, 'Z');
    IMUParser_AddByte(&msgTest, RX_DATA_HEAD_BYTE);
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_DATA_TYPE, Parserstate);
}

void test_IMUParser_LooksForDataTypeAfterValidHeadByte(void)
{
    IMUParser_AddByte(&msgTest, RX_DATA_HEAD_BYTE);
    
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_DATA_TYPE, Parserstate);
}

void test_IMUParser_LooksForDataAfterValidDataType(void)
{
    IMUParser_AddByte(&msgTest, RX_DATA_HEAD_BYTE);
    IMUParser_AddByte(&msgTest, RX_DATA_TYPE_ANGULAR);
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_DATA, Parserstate);
}

void test_IMUParser_LooksForChecksumAfterData(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x04, 0x04, 0x02, 0x02, 0x05, 0x05, 0x06, 0x06};
    sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_CHECKSUM, Parserstate);
}

void test_IMUParser_Returns_DATA_FRAME_READY_WhenReceivingValidMsg(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x04, 0x04, 0x02, 0x02, 0x05, 0x05, 0x06, 0x06, 0xCA};
    Parser_Return_Status_t status = sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL(PARSER_DATA_FRAME_READY, status);
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_START, Parserstate);
}

void test_IMUParser_Returns_CHECKSUM_ERROR_WhenReceivingInvalidChecksum(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x04, 0x04, 0x02, 0x02, 0x05, 0x05, 0x06, 0x06, 0x00};
    Parser_Return_Status_t status = sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL(PARSER_CHECKSUM_ERROR, status);
    TEST_ASSERT_EQUAL(PARSER_LOOKING_FOR_START, Parserstate);
}

void test_IMUParser_DecodesFieldsAfterValidFrame(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x04, 0x04, 0x02, 0x02, 0x05, 0x05, 0x06, 0x06, 0xCA};
    sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL_HEX16(0x0404, msgTest.roll);
    TEST_ASSERT_EQUAL_HEX16(0x0202, msgTest.pitch);
    TEST_ASSERT_EQUAL_HEX16(0x0505, msgTest.yaw);
}

void test_IMUParser_GoodFrameDecodesAfterBadFrame(void)
{
    uint8_t bad[]  = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x04, 0x04, 0x02, 0x02, 0x05, 0x05, 0x39, 0xff, 0x00};
    uint8_t good[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x64, 0x00, 0x90, 0x01, 0xC8, 0x08, 0x77, 0xdf, 0xC3};
    expected.yaw = 0x08C8;
    expected.roll = 0x0064;
    expected.pitch = 0x0190;
    sendMessage(bad, DIMENSION_OF(bad));
    sendMessage(good, DIMENSION_OF(good));
    TEST_ASSERT_EQUAL_HEX16(expected.yaw, msgTest.yaw);
    TEST_ASSERT_EQUAL_HEX16(expected.roll, msgTest.roll);
    TEST_ASSERT_EQUAL_HEX16(expected.pitch, msgTest.pitch);
}

void test_IMUParser_TwoFramesBackToBackBothDecode(void)
{
    uint8_t msg1[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x12, 0x05, 0xA0, 0xFB, 0x44, 0x10, 0x00, 0x20, 0xCE};
    uint8_t msg2[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x00, 0x80, 0xFF, 0x7F, 0x33, 0xE2, 0x19, 0x01, 0xD5};

    expected.yaw = 0x1044;
    sendMessage(msg1, DIMENSION_OF(msg1));
    TEST_ASSERT_EQUAL_HEX16(expected.yaw, msgTest.yaw);
    expected.yaw = 0xE233;
    sendMessage(msg2, DIMENSION_OF(msg2));
    TEST_ASSERT_EQUAL_HEX16(expected.yaw, msgTest.yaw);
}

void test_IMUParser_BadChecksumLeavesMessageUnchanged(void)
{
    msgTest.roll = 0xAAAA;
    msgTest.pitch = 0xBBBB;
    msgTest.yaw = 0xCCCC;
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x64, 0x00, 0x90, 0x01, 0xC8, 0x08, 0x08, 0x03, 0x00}; 
    sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL_HEX16(0xAAAA, msgTest.roll);
    TEST_ASSERT_EQUAL_HEX16(0xBBBB, msgTest.pitch);
    TEST_ASSERT_EQUAL_HEX16(0xCCCC, msgTest.yaw);
}

void test_IMUParser_ZeroChecksumIsRejectedWhenSumIsNotZero(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0x04, 0x04, 0x02, 0x02, 0x05, 0x05, 0x00};
    msgTest.yaw = 0xAAAA;
    sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL_HEX16(0xAAAA, msgTest.yaw);
}

void test_Parser_ChecksumAboveFFIsTruncatedTo8Bits(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xA0};

    sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL_HEX16(0xffff, msgTest.roll);
    TEST_ASSERT_EQUAL_HEX16(0xffff, msgTest.pitch);
    TEST_ASSERT_EQUAL_HEX16(0xffff, msgTest.yaw);
}

void test_IMUParser_HeaderByteInsidePayloadDoesNotDisturbFrame(void)
{
    uint8_t msg[] = {RX_DATA_HEAD_BYTE, RX_DATA_TYPE_ANGULAR, RX_DATA_TYPE_ANGULAR, 0x00, RX_DATA_HEAD_BYTE, 0x01, 0xC8, 0x08, 0x08, 0x08, 0x31};

    expected.yaw = 0x08C8;
    sendMessage(msg, DIMENSION_OF(msg));
    TEST_ASSERT_EQUAL_HEX16(expected.yaw, msgTest.yaw);
}


#endif // TEST
