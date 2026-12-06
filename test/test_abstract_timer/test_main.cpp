// AbstractTimer: one-shot software timer driven by the 1 ms interrupt.
#include <unity.h>
#include "Arduino.h"
#include "AbstractTimer.h"

class CountingTimer : public AbstractTimer
{
public:
  explicit CountingTimer(unsigned long interval) : count(0) { _updateInterval = interval; }
  void triggered() { count++; }
  int count;
};

void setUp() { fake::reset(); }
void tearDown() {}

void test_new_timer_is_inactive_and_never_fires()
{
  CountingTimer t(100);
  TEST_ASSERT_FALSE(t.isActive());
  t.update(1000);
  TEST_ASSERT_EQUAL(0, t.count);
}

void test_fires_once_the_interval_has_passed()
{
  CountingTimer t(100);
  fake::setMillis(1000);
  t.arm();
  TEST_ASSERT_TRUE(t.isActive());

  // Fires when more than the interval has elapsed, i.e. 1 ms after it.
  t.update(1100);
  TEST_ASSERT_EQUAL(0, t.count);
  TEST_ASSERT_TRUE(t.isActive());

  t.update(1101);
  TEST_ASSERT_EQUAL(1, t.count);
  TEST_ASSERT_FALSE(t.isActive());
}

void test_is_one_shot()
{
  CountingTimer t(10);
  t.arm();
  t.update(11);
  t.update(50);
  t.update(500);
  TEST_ASSERT_EQUAL(1, t.count);
}

void test_arm_while_running_keeps_the_original_start()
{
  CountingTimer t(100);
  fake::setMillis(0);
  t.arm();
  fake::setMillis(80);
  t.arm();  // No effect: already running
  t.update(101);
  TEST_ASSERT_EQUAL(1, t.count);
}

void test_stop_cancels_the_timer()
{
  CountingTimer t(100);
  t.arm();
  t.stop();
  TEST_ASSERT_FALSE(t.isActive());
  t.update(500);
  TEST_ASSERT_EQUAL(0, t.count);
}

void test_rearm_after_firing_starts_from_now()
{
  CountingTimer t(100);
  t.arm();
  t.update(101);
  TEST_ASSERT_EQUAL(1, t.count);

  fake::setMillis(300);
  t.arm();
  t.update(400);
  TEST_ASSERT_EQUAL(1, t.count);
  t.update(401);
  TEST_ASSERT_EQUAL(2, t.count);
}

void test_rearm_after_stop_starts_from_now()
{
  CountingTimer t(100);
  t.arm();
  fake::setMillis(50);
  t.stop();
  t.arm();
  t.update(101);  // Would have fired under the first arm()
  TEST_ASSERT_EQUAL(0, t.count);
  t.update(151);
  TEST_ASSERT_EQUAL(1, t.count);
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_new_timer_is_inactive_and_never_fires);
  RUN_TEST(test_fires_once_the_interval_has_passed);
  RUN_TEST(test_is_one_shot);
  RUN_TEST(test_arm_while_running_keeps_the_original_start);
  RUN_TEST(test_stop_cancels_the_timer);
  RUN_TEST(test_rearm_after_firing_starts_from_now);
  RUN_TEST(test_rearm_after_stop_starts_from_now);
  return UNITY_END();
}
