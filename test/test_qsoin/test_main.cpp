// QSOin: debounced COR input (active low).
#include <unity.h>
#include "Arduino.h"
#include "QSOin.h"

const uint8_t PIN = 11;
const unsigned long DEBOUNCE = 30;

void setUp() { fake::reset(); }
void tearDown() {}

// Call getState() once per millisecond for ms milliseconds, as loop() would.
int poll(QSOin & in, unsigned long ms)
{
  int state = in.getState();
  for (unsigned long i = 0; i < ms; i++) {
    fake::advanceMillis(1);
    state = in.getState();
  }
  return state;
}

void test_starts_inactive()
{
  QSOin in(PIN, DEBOUNCE);
  TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, in.getState());
}

void test_starts_inactive_even_if_cor_is_already_active()
{
  fake::setPin(PIN, QSO_ACTIVE);
  QSOin in(PIN, DEBOUNCE);
  TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, in.getState());
}

void test_becomes_active_once_cor_is_stable_for_the_debounce_time()
{
  QSOin in(PIN, DEBOUNCE);
  fake::setPin(PIN, QSO_ACTIVE);
  TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, poll(in, DEBOUNCE - 1));
  TEST_ASSERT_EQUAL(QSO_ACTIVE, poll(in, 1));
}

void test_short_glitch_is_ignored()
{
  QSOin in(PIN, DEBOUNCE);
  fake::setPin(PIN, QSO_ACTIVE);
  poll(in, DEBOUNCE - 5);
  fake::setPin(PIN, !QSO_ACTIVE);
  TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, poll(in, DEBOUNCE * 3));
}

void test_bouncing_input_restarts_the_debounce_time()
{
  QSOin in(PIN, DEBOUNCE);
  for (int i = 0; i < 10; i++) {
    fake::setPin(PIN, QSO_ACTIVE);
    TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, poll(in, DEBOUNCE / 2));
    fake::setPin(PIN, !QSO_ACTIVE);
    TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, poll(in, 2));
  }
  fake::setPin(PIN, QSO_ACTIVE);
  TEST_ASSERT_EQUAL(QSO_ACTIVE, poll(in, DEBOUNCE));
}

void test_release_is_debounced_too()
{
  QSOin in(PIN, DEBOUNCE);
  fake::setPin(PIN, QSO_ACTIVE);
  poll(in, DEBOUNCE);
  fake::setPin(PIN, !QSO_ACTIVE);
  TEST_ASSERT_EQUAL(QSO_ACTIVE, poll(in, DEBOUNCE - 1));
  TEST_ASSERT_NOT_EQUAL(QSO_ACTIVE, poll(in, 1));
}

void test_short_dropout_during_a_qso_is_ignored()
{
  QSOin in(PIN, DEBOUNCE);
  fake::setPin(PIN, QSO_ACTIVE);
  poll(in, DEBOUNCE);
  fake::setPin(PIN, !QSO_ACTIVE);
  poll(in, DEBOUNCE - 5);
  fake::setPin(PIN, QSO_ACTIVE);
  TEST_ASSERT_EQUAL(QSO_ACTIVE, poll(in, DEBOUNCE * 3));
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_starts_inactive);
  RUN_TEST(test_starts_inactive_even_if_cor_is_already_active);
  RUN_TEST(test_becomes_active_once_cor_is_stable_for_the_debounce_time);
  RUN_TEST(test_short_glitch_is_ignored);
  RUN_TEST(test_bouncing_input_restarts_the_debounce_time);
  RUN_TEST(test_release_is_debounced_too);
  RUN_TEST(test_short_dropout_during_a_qso_is_ignored);
  return UNITY_END();
}
