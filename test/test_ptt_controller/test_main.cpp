// PTTController: relays the COR to the PTT and fan, with the TX time-out.
// Uses the real settings from Repeater.h.
#include <unity.h>
#include "Arduino.h"
#include "Sim.h"
#include "Repeater.h"
#include "PTT.h"
#include "FAN.h"
#include "QSOin.h"
#include "PTTController.h"

// Margin for the few milliseconds of debounce and timer granularity.
const unsigned long SLACK = 50;

PTT * ptt;
FAN * fan;
QSOin * cor;
PTTController * ctrl;

void setUp()
{
  fake::reset();
  ptt = new PTT(PTT_OUT, PTT_TIME);
  fan = new FAN(FAN_OUT, FAN_TIME);
  cor = new QSOin(QSO_IN, QSO_DEBOUNCE_TIME);
  ctrl = new PTTController(ptt, cor, fan, MAX_PTT_DOWN_TIME);
}

void tearDown()
{
  delete ctrl;
  delete cor;
  delete fan;
  delete ptt;
}

// Run the firmware for ms milliseconds: one interrupt tick, then one pass of loop().
void run(unsigned long ms)
{
  for (unsigned long i = 0; i < ms; i++) {
    isrTick({ptt, fan, ctrl});
    ctrl->runSTM();
  }
}

void userKeys() { fake::setPin(QSO_IN, LOW); }
void userUnkeys() { fake::setPin(QSO_IN, HIGH); }
bool transmitting() { return fake::pinLevel(PTT_OUT) == LOW; }
bool fanOn() { return fake::pinLevel(FAN_OUT) == HIGH; }

void test_idle_with_no_signal()
{
  run(10000);
  TEST_ASSERT_FALSE(transmitting());
  TEST_ASSERT_FALSE(fanOn());
}

void test_relays_a_user()
{
  userKeys();
  run(QSO_DEBOUNCE_TIME + SLACK);
  TEST_ASSERT_TRUE(transmitting());
  TEST_ASSERT_TRUE(fanOn());
  TEST_ASSERT_TRUE(fake::logged("PTT: TX"));
}

void test_short_cor_glitch_does_not_key()
{
  userKeys();
  run(QSO_DEBOUNCE_TIME / 2);
  userUnkeys();
  run(10000);
  TEST_ASSERT_FALSE(transmitting());
  TEST_ASSERT_FALSE(fake::logged("PTT: TX"));
}

void test_holds_ptt_for_the_hang_time_then_fan_runs_on()
{
  userKeys();
  run(QSO_DEBOUNCE_TIME + SLACK);
  userUnkeys();

  run(PTT_TIME - SLACK);
  TEST_ASSERT_TRUE(transmitting());
  run(2 * SLACK);
  TEST_ASSERT_FALSE(transmitting());
  TEST_ASSERT_TRUE(fake::logged("PTT: idle"));

  TEST_ASSERT_TRUE(fanOn());
  run(FAN_TIME - PTT_TIME - 2 * SLACK);
  TEST_ASSERT_TRUE(fanOn());
  run(2 * SLACK);
  TEST_ASSERT_FALSE(fanOn());
}

void test_user_rekeying_in_the_hang_time_stays_on_air()
{
  userKeys();
  run(5000);
  userUnkeys();
  run(PTT_TIME / 2);
  userKeys();
  run(PTT_TIME * 3);
  TEST_ASSERT_TRUE(transmitting());
}

void test_cuts_off_a_user_at_the_time_out()
{
  userKeys();
  run(MAX_PTT_DOWN_TIME - SLACK);
  TEST_ASSERT_TRUE(transmitting());

  run(PTT_TIME + 2 * SLACK);
  TEST_ASSERT_FALSE(transmitting());
  TEST_ASSERT_TRUE(fake::logged("PTT: time-out, holding"));

  // Still cut off while they keep transmitting; the fan stops too.
  run(MAX_PTT_DOWN_TIME);
  TEST_ASSERT_FALSE(transmitting());
  TEST_ASSERT_FALSE(fanOn());
}

void test_cut_off_user_is_relayed_again_after_unkeying()
{
  userKeys();
  run(MAX_PTT_DOWN_TIME + PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());

  userUnkeys();
  run(QSO_DEBOUNCE_TIME + SLACK);
  userKeys();
  run(QSO_DEBOUNCE_TIME + SLACK);
  TEST_ASSERT_TRUE(transmitting());

  // With a fresh time-out.
  run(MAX_PTT_DOWN_TIME - 2 * SLACK);
  TEST_ASSERT_TRUE(transmitting());
}

void test_time_out_restarts_with_each_over()
{
  for (int over = 0; over < 3; over++) {
    userKeys();
    run(MAX_PTT_DOWN_TIME - 10000);
    TEST_ASSERT_TRUE(transmitting());
    userUnkeys();
    run(5000);
  }
}

void test_external_request_keys_without_a_user()
{
  ctrl->externalPTTrequest();
  run(1);
  TEST_ASSERT_TRUE(transmitting());
  TEST_ASSERT_TRUE(fanOn());

  ctrl->externalPTTrelease();
  run(PTT_TIME - SLACK);
  TEST_ASSERT_TRUE(transmitting());
  run(2 * SLACK);
  TEST_ASSERT_FALSE(transmitting());
}

void test_external_release_does_not_drop_a_user()
{
  userKeys();
  run(5000);
  ctrl->externalPTTrequest();
  run(5000);
  ctrl->externalPTTrelease();
  run(PTT_TIME * 3);
  TEST_ASSERT_TRUE(transmitting());
}

void test_external_request_does_not_reset_the_time_out()
{
  // Backlog #6: a beacon in the middle of an over must not extend it.
  userKeys();
  run(MAX_PTT_DOWN_TIME / 2);
  ctrl->externalPTTrequest();
  run(20000);
  ctrl->externalPTTrelease();
  run(MAX_PTT_DOWN_TIME / 2 - 20000 + PTT_TIME + 2 * SLACK);
  TEST_ASSERT_FALSE(transmitting());
}

void test_cut_off_user_stays_cut_off_after_an_external_request()
{
  userKeys();
  run(MAX_PTT_DOWN_TIME + PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());

  ctrl->externalPTTrequest();
  run(20000);
  TEST_ASSERT_TRUE(transmitting());
  ctrl->externalPTTrelease();
  run(PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());
  run(MAX_PTT_DOWN_TIME);
  TEST_ASSERT_FALSE(transmitting());
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_idle_with_no_signal);
  RUN_TEST(test_relays_a_user);
  RUN_TEST(test_short_cor_glitch_does_not_key);
  RUN_TEST(test_holds_ptt_for_the_hang_time_then_fan_runs_on);
  RUN_TEST(test_user_rekeying_in_the_hang_time_stays_on_air);
  RUN_TEST(test_cuts_off_a_user_at_the_time_out);
  RUN_TEST(test_cut_off_user_is_relayed_again_after_unkeying);
  RUN_TEST(test_time_out_restarts_with_each_over);
  RUN_TEST(test_external_request_keys_without_a_user);
  RUN_TEST(test_external_release_does_not_drop_a_user);
  RUN_TEST(test_external_request_does_not_reset_the_time_out);
  RUN_TEST(test_cut_off_user_stays_cut_off_after_an_external_request);
  return UNITY_END();
}
