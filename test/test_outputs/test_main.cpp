// PTT and FAN: outputs that switch off after a hang / run-on time.
#include <unity.h>
#include "Arduino.h"
#include "Sim.h"
#include "PTT.h"
#include "FAN.h"

const uint8_t PIN = 5;
const unsigned long HANG = 100;

void setUp() { fake::reset(); }
void tearDown() {}

// Advance ms milliseconds of interrupt ticks.
void run(AbstractTimer & t, unsigned long ms)
{
  for (unsigned long i = 0; i < ms; i++) isrTick({&t});
}

// --- PTT (active low) ---

void test_ptt_starts_released()
{
  fake::setPin(PIN, LOW);
  PTT ptt(PIN, HANG);
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

void test_ptt_tx_keys_at_once()
{
  PTT ptt(PIN, HANG);
  ptt.tx();
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
}

void test_ptt_releases_after_the_hang_time()
{
  PTT ptt(PIN, HANG);
  ptt.tx();
  ptt.requestRelease();
  run(ptt, HANG);
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
  run(ptt, 1);
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

void test_ptt_tx_during_hang_time_cancels_the_release()
{
  PTT ptt(PIN, HANG);
  ptt.tx();
  ptt.requestRelease();
  run(ptt, HANG / 2);
  ptt.tx();
  run(ptt, HANG * 3);
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
  TEST_ASSERT_FALSE(ptt.isActive());
}

void test_ptt_repeated_release_requests_do_not_extend_the_hang_time()
{
  // loop() calls requestRelease() on every pass while idle.
  PTT ptt(PIN, HANG);
  ptt.tx();
  for (unsigned long i = 0; i <= HANG; i++) {
    ptt.requestRelease();
    run(ptt, 1);
  }
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

void test_ptt_release_request_when_not_transmitting_does_nothing()
{
  PTT ptt(PIN, HANG);
  ptt.requestRelease();
  TEST_ASSERT_FALSE(ptt.isActive());
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

void test_ptt_can_key_again_after_release()
{
  PTT ptt(PIN, HANG);
  ptt.tx();
  ptt.requestRelease();
  run(ptt, HANG + 1);
  ptt.tx();
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
  ptt.requestRelease();
  run(ptt, HANG + 1);
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

// --- FAN (active high) ---

void test_fan_starts_off()
{
  FAN fan(PIN, HANG);
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
}

void test_fan_on_switches_on_at_once()
{
  FAN fan(PIN, HANG);
  fan.on();
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

void test_fan_runs_on_then_switches_off()
{
  FAN fan(PIN, HANG);
  fan.on();
  fan.requestOff();
  run(fan, HANG);
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
  run(fan, 1);
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
}

void test_fan_on_during_run_on_cancels_the_switch_off()
{
  FAN fan(PIN, HANG);
  fan.on();
  fan.requestOff();
  run(fan, HANG / 2);
  fan.on();
  run(fan, HANG * 3);
  TEST_ASSERT_EQUAL(HIGH, fake::pinLevel(PIN));
}

void test_fan_repeated_off_requests_do_not_extend_the_run_on()
{
  FAN fan(PIN, HANG);
  fan.on();
  for (unsigned long i = 0; i <= HANG; i++) {
    fan.requestOff();
    run(fan, 1);
  }
  TEST_ASSERT_EQUAL(LOW, fake::pinLevel(PIN));
}

void test_fan_off_request_when_off_does_nothing()
{
  FAN fan(PIN, HANG);
  fan.requestOff();
  TEST_ASSERT_FALSE(fan.isActive());
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_ptt_starts_released);
  RUN_TEST(test_ptt_tx_keys_at_once);
  RUN_TEST(test_ptt_releases_after_the_hang_time);
  RUN_TEST(test_ptt_tx_during_hang_time_cancels_the_release);
  RUN_TEST(test_ptt_repeated_release_requests_do_not_extend_the_hang_time);
  RUN_TEST(test_ptt_release_request_when_not_transmitting_does_nothing);
  RUN_TEST(test_ptt_can_key_again_after_release);
  RUN_TEST(test_fan_starts_off);
  RUN_TEST(test_fan_on_switches_on_at_once);
  RUN_TEST(test_fan_runs_on_then_switches_off);
  RUN_TEST(test_fan_on_during_run_on_cancels_the_switch_off);
  RUN_TEST(test_fan_repeated_off_requests_do_not_extend_the_run_on);
  RUN_TEST(test_fan_off_request_when_off_does_nothing);
  return UNITY_END();
}
