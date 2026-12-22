#include <unity.h>
#include "arm_protocol.h"

#include <cmath>
#include <cstring>

void test_valid_joint_line_and_order() {
    const char* text = "-34,45,-36,40";
    const auto result = arm::parse_command(text, std::strlen(text));
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, -34.0F, result.positions[0]);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 45.0F, result.positions[1]);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, -36.0F, result.positions[2]);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 40.0F, result.positions[3]);
}

void test_whitespace_and_crlf() {
    const char* text = " \t 0 , 45.0, -36 ,40 \r\n";
    const auto result = arm::parse_command(text, std::strlen(text));
    TEST_ASSERT_TRUE(result);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 45.0F, result.positions[1]);
}

void test_missing_and_extra_fields() {
    const char* missing = "0,0,0";
    const char* extra = "0,0,0,0,5";
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::field_count), static_cast<int>(arm::parse_command(missing, std::strlen(missing)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::field_count), static_cast<int>(arm::parse_command(extra, std::strlen(extra)).error));
}

void test_non_numeric_and_nonfinite() {
    const char* word = "0,0,no,0";
    const char* nan = "0,0,NaN,0";
    const char* infinity = "0,0,inf,0";
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::non_numeric), static_cast<int>(arm::parse_command(word, std::strlen(word)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::non_finite), static_cast<int>(arm::parse_command(nan, std::strlen(nan)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::non_finite), static_cast<int>(arm::parse_command(infinity, std::strlen(infinity)).error));
}

void test_channel_limits_and_blank() {
    const char* base_low = "-34.1,0,0,0";
    const char* shoulder_high = "0,45.1,0,0";
    const char* elbow_low = "0,0,-36.1,0";
    const char* gripper_high = "0,0,0,40.1";
    const char* blank = " \r\n\t";
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::out_of_range), static_cast<int>(arm::parse_command(base_low, std::strlen(base_low)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::out_of_range), static_cast<int>(arm::parse_command(shoulder_high, std::strlen(shoulder_high)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::out_of_range), static_cast<int>(arm::parse_command(elbow_low, std::strlen(elbow_low)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::out_of_range), static_cast<int>(arm::parse_command(gripper_high, std::strlen(gripper_high)).error));
    TEST_ASSERT_EQUAL(static_cast<int>(arm::ParseError::empty), static_cast<int>(arm::parse_command(blank, std::strlen(blank)).error));
}

void test_motion_is_smooth_and_axis_sequenced() {
    arm::Motion motion(0.0F);
    motion.set_target({3.0F, -2.0F, 1.0F, 4.0F});
    TEST_ASSERT_TRUE(motion.advance(1.0F));
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 1.0F, motion.current()[0]);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 0.0F, motion.current()[1]);
    TEST_ASSERT_FALSE(motion.advance(0.0F));
    TEST_ASSERT_TRUE(motion.advance(1.0F));
    TEST_ASSERT_TRUE(motion.advance(1.0F));
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 3.0F, motion.current()[0]);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 0.0F, motion.current()[1]);
    TEST_ASSERT_TRUE(motion.advance(1.0F));
    TEST_ASSERT_FLOAT_WITHIN(0.001F, -1.0F, motion.current()[1]);
    TEST_ASSERT_FLOAT_WITHIN(0.001F, 0.0F, motion.current()[2]);
}

int main(int, char**) {
    UNITY_BEGIN();
    RUN_TEST(test_valid_joint_line_and_order);
    RUN_TEST(test_whitespace_and_crlf);
    RUN_TEST(test_missing_and_extra_fields);
    RUN_TEST(test_non_numeric_and_nonfinite);
    RUN_TEST(test_channel_limits_and_blank);
    RUN_TEST(test_motion_is_smooth_and_axis_sequenced);
    return UNITY_END();
}
