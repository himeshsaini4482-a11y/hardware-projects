#include <unity.h>
#include "line_logic.h"
using line_robot::Controller;
using line_robot::Command;
void setUp() {}
void tearDown() {}
void startup_disabled() {
  Controller c; const uint16_t s[] = {0, 1000, 1000, 0};
  Command o = c.update(s, true, true, true, false);
  TEST_ASSERT_FALSE(o.armed); TEST_ASSERT_EQUAL_INT16(0, o.left); TEST_ASSERT_EQUAL_INT16(0, o.right);
}
void centered_tracks_symmetrically() {
  Controller c; const uint16_t s[] = {0,1000,1000,0};
  Command o = c.update(s,true,true,true,true);
  TEST_ASSERT_TRUE(o.armed); TEST_ASSERT_EQUAL_INT16(o.left,o.right);
}
void right_line_turns_right() {
  Controller c; const uint16_t s[] = {0,0,0,1000};
  Command o = c.update(s,true,true,true,true);
  TEST_ASSERT_TRUE(o.armed); TEST_ASSERT_GREATER_THAN_INT16(o.right,o.left);
}
void line_loss_stops_and_latches() {
  Controller c; const uint16_t line[] = {0,1000,1000,0}; const uint16_t lost[] = {0,0,0,0};
  TEST_ASSERT_TRUE(c.update(line,true,true,true,true).armed);
  TEST_ASSERT_FALSE(c.update(lost,true,true,true,true).armed);
  TEST_ASSERT_FALSE(c.update(line,true,true,true,true).armed);
  TEST_ASSERT_FALSE(c.update(line,true,true,true,false).armed);
  TEST_ASSERT_TRUE(c.update(line,true,true,true,true).armed);
}
void stale_or_faulted_samples_stop() {
  Controller c; const uint16_t s[] = {0,1000,1000,0};
  TEST_ASSERT_TRUE(c.update(s,true,true,true,true).armed);
  TEST_ASSERT_FALSE(c.update(s,true,false,true,false).armed);
  TEST_ASSERT_FALSE(c.update(s,true,true,false,true).armed);
}
void bad_calibration_and_out_of_range_stop() {
  Controller c; const uint16_t good[] = {0,1000,1000,0}; const uint16_t bad[] = {0,1001,0,0};
  TEST_ASSERT_FALSE(c.update(good,false,true,true,true).armed);
  TEST_ASSERT_FALSE(c.update(bad,true,true,true,false).armed);
  TEST_ASSERT_FALSE(c.update(0,true,true,true,true).armed);
}
static int run_all_tests() {
  UNITY_BEGIN();
  RUN_TEST(startup_disabled); RUN_TEST(centered_tracks_symmetrically);
  RUN_TEST(right_line_turns_right); RUN_TEST(line_loss_stops_and_latches);
  RUN_TEST(stale_or_faulted_samples_stop); RUN_TEST(bad_calibration_and_out_of_range_stop);
  return UNITY_END();
}
#ifdef ARDUINO
#include <Arduino.h>
void setup() { delay(1000); (void)run_all_tests(); }
void loop() {}
#else
int main(int, char**) { return run_all_tests(); }
#endif
