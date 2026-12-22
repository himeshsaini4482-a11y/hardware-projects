#include <unity.h>
#include "control_core.h"

void test_straight_target_is_equal_on_both_sides() {
  const WheelTargets w = pathToWheelTargets(2.5f, 0.0f, 0.542f, 2.77778f, 1.962f);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.5f, w.left_mps);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.5f, w.right_mps);
}

void test_curve_cap_respects_lateral_acceleration() {
  const float k = 0.5f;
  const float a = 1.962f;
  const WheelTargets w = pathToWheelTargets(2.77778f, k, 0.542f, 2.77778f, a);
  const float centre = 0.5f * (w.left_mps + w.right_mps);
  TEST_ASSERT_TRUE(centre < 2.77778f);
  TEST_ASSERT_FLOAT_WITHIN(0.002f, a, centre * centre * k);
  TEST_ASSERT_TRUE(w.left_mps < w.right_mps);
}

void test_straight_speed_is_bounded() {
  const WheelTargets w = pathToWheelTargets(4.0f, 0.0f, 0.542f, 2.77778f, 1.962f);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.77778f, w.left_mps);
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.77778f, w.right_mps);
}

void test_acceleration_and_braking_slew() {
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.04f, slewSpeed(0.0f, 1.0f, 0.4f, 1.0f, 0.1f));
  TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.90f, slewSpeed(1.0f, 0.0f, 0.4f, 1.0f, 0.1f));
}

void test_safety_or_stale_command_inhibits_motion() {
  TEST_ASSERT_TRUE(mayDrive(true, true, true));
  TEST_ASSERT_FALSE(mayDrive(false, true, true));
  TEST_ASSERT_FALSE(mayDrive(true, false, true));
  TEST_ASSERT_FALSE(mayDrive(true, true, false));
}

int main(int argc, char **argv) {
  UNITY_BEGIN();
  RUN_TEST(test_straight_target_is_equal_on_both_sides);
  RUN_TEST(test_curve_cap_respects_lateral_acceleration);
  RUN_TEST(test_straight_speed_is_bounded);
  RUN_TEST(test_acceleration_and_braking_slew);
  RUN_TEST(test_safety_or_stale_command_inhibits_motion);
  return UNITY_END();
}
