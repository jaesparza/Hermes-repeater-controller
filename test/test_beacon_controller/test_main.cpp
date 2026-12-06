// BeaconController: plays a beacon every BEACON_TIME, keying the PTT through
// the PTTController. Uses the real settings from Repeater.h and the fake
// DFPlayer; the tests drive the DFPlayer's BUSY pin (IRQ_BEACON) themselves.
#include <unity.h>
#include "Arduino.h"
#include "FakeDFPlayer.h"
#include "Sim.h"
#include "Repeater.h"
#include "PTT.h"
#include "FAN.h"
#include "QSOin.h"
#include "Beacon.h"
#include "PTTController.h"
#include "BeaconController.h"

const unsigned long SLACK = 50;

PTT * ptt;
FAN * fan;
QSOin * cor;
Beacon * beacon;
PTTController * ctrl;
BeaconController * beacons;
bool keyedSinceCheck;

// Build the controller as setup() in RepeaterControl.ino does.
void boot(bool playerAnswers)
{
  fake::dfplayer.beginResult = playerAnswers;
  ptt = new PTT(PTT_OUT, PTT_TIME);
  fan = new FAN(FAN_OUT, FAN_TIME);
  cor = new QSOin(QSO_IN, QSO_DEBOUNCE_TIME);
  beacon = new Beacon();
  beacon->init();
  ctrl = new PTTController(ptt, cor, fan, MAX_PTT_DOWN_TIME);
  beacons = new BeaconController(BEACON_TIME, beacon, cor, ctrl);
  beacons->init();
  keyedSinceCheck = false;
}

void setUp()
{
  fake::reset();
  fake::resetDFPlayer();
  ptt = 0;
}

void tearDown()
{
  if (!ptt) return;
  delete beacons;
  delete ctrl;
  delete beacon;  // Leaks the player and serial port it made: harmless here
  delete cor;
  delete fan;
  delete ptt;
}

bool transmitting() { return fake::pinLevel(PTT_OUT) == LOW; }

// Run the firmware for ms milliseconds: one interrupt tick, then one pass of loop().
void run(unsigned long ms)
{
  for (unsigned long i = 0; i < ms; i++) {
    isrTick({ptt, fan, ctrl, beacons});
    ctrl->runSTM();
    beacons->runSTM();
    if (transmitting()) keyedSinceCheck = true;
  }
}

void busy(bool playing) { fake::setPin(IRQ_BEACON, playing ? LOW : HIGH); }

// Run until just after the beacon timer fires and the PTT is keyed.
void runToBeacon() { run(BEACON_TIME + 2); }

void test_no_beacon_before_the_interval()
{
  boot(true);
  run(BEACON_TIME - SLACK);
  TEST_ASSERT_EQUAL(0, fake::dfplayer.playCalls);
  TEST_ASSERT_FALSE(keyedSinceCheck);
}

void test_long_beacon_when_idle()
{
  boot(true);
  runToBeacon();
  TEST_ASSERT_EQUAL(1, fake::dfplayer.playCalls);
  TEST_ASSERT_EQUAL(LONG_BEACON_NUMBER, fake::dfplayer.lastPlayed);
  TEST_ASSERT_TRUE(fake::logged("Beacon: long"));
  TEST_ASSERT_TRUE(transmitting());
}

void test_short_beacon_during_a_qso()
{
  boot(true);
  run(BEACON_TIME - 10000);
  fake::setPin(QSO_IN, LOW);
  run(10000 + 2);
  TEST_ASSERT_EQUAL(1, fake::dfplayer.playCalls);
  TEST_ASSERT_EQUAL(SHORT_BEACON_NUMBER, fake::dfplayer.lastPlayed);
  TEST_ASSERT_TRUE(fake::logged("Beacon: short"));
}

void test_keys_for_the_whole_beacon_then_releases()
{
  boot(true);
  runToBeacon();
  busy(true);
  run(30000);
  TEST_ASSERT_TRUE(transmitting());

  busy(false);
  run(1);
  TEST_ASSERT_TRUE(fake::logged("Beacon: done"));
  run(PTT_TIME - SLACK);
  TEST_ASSERT_TRUE(transmitting());
  run(2 * SLACK);
  TEST_ASSERT_FALSE(transmitting());
  TEST_ASSERT_EQUAL(0, fake::dfplayer.stopCalls);
}

void test_next_beacon_comes_one_interval_after_the_last_ended()
{
  boot(true);
  runToBeacon();
  busy(true);
  run(30000);
  busy(false);
  run(1);

  run(BEACON_TIME - SLACK);
  TEST_ASSERT_EQUAL(1, fake::dfplayer.playCalls);
  run(2 * SLACK);
  TEST_ASSERT_EQUAL(2, fake::dfplayer.playCalls);
}

void test_gives_up_if_the_player_does_not_start()
{
  boot(true);
  runToBeacon();  // BUSY never goes low
  run(BEACON_START_TIMEOUT - SLACK);
  TEST_ASSERT_TRUE(transmitting());
  TEST_ASSERT_FALSE(fake::logged("Beacon: player did not start"));

  run(2 * SLACK);
  TEST_ASSERT_TRUE(fake::logged("Beacon: player did not start"));
  run(PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());

  // Tries again at the next interval.
  run(BEACON_TIME);
  TEST_ASSERT_EQUAL(2, fake::dfplayer.playCalls);
}

void test_stops_a_beacon_that_plays_too_long()
{
  boot(true);
  runToBeacon();
  busy(true);  // BUSY stuck low
  run(BEACON_MAX_TIME - SLACK);
  TEST_ASSERT_TRUE(transmitting());
  TEST_ASSERT_EQUAL(0, fake::dfplayer.stopCalls);

  run(2 * SLACK);
  TEST_ASSERT_EQUAL(1, fake::dfplayer.stopCalls);
  TEST_ASSERT_TRUE(fake::logged("Beacon: too long, stopped"));
  run(PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());
}

void test_skips_beacons_if_the_player_did_not_answer_at_boot()
{
  boot(false);
  run(3 * BEACON_TIME + SLACK);
  TEST_ASSERT_EQUAL(0, fake::dfplayer.playCalls);
  TEST_ASSERT_FALSE(keyedSinceCheck);
  TEST_ASSERT_TRUE(fake::logged("Beacon: player not ready, skipped"));
}

void test_still_relays_users_if_the_player_did_not_answer()
{
  boot(false);
  run(BEACON_TIME + SLACK);
  fake::setPin(QSO_IN, LOW);
  run(QSO_DEBOUNCE_TIME + SLACK);
  TEST_ASSERT_TRUE(transmitting());
}

void test_beacon_during_an_over_does_not_extend_the_time_out()
{
  // Open follow-up for backlog #6: the user is still cut off at the time-out.
  boot(true);
  unsigned long keyAt = BEACON_TIME - MAX_PTT_DOWN_TIME / 2;
  run(keyAt);
  fake::setPin(QSO_IN, LOW);
  run(MAX_PTT_DOWN_TIME / 2 + 2);
  TEST_ASSERT_EQUAL(SHORT_BEACON_NUMBER, fake::dfplayer.lastPlayed);
  busy(true);
  run(20000);
  busy(false);
  run(MAX_PTT_DOWN_TIME / 2 - 20000 - SLACK);
  TEST_ASSERT_TRUE(transmitting());
  run(PTT_TIME + 2 * SLACK);
  TEST_ASSERT_FALSE(transmitting());
}

void test_cut_off_user_stays_cut_off_after_a_beacon()
{
  boot(true);
  run(BEACON_TIME - MAX_PTT_DOWN_TIME - 60000);
  fake::setPin(QSO_IN, LOW);
  run(MAX_PTT_DOWN_TIME + PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());

  run(60000);  // Beacon starts
  TEST_ASSERT_TRUE(transmitting());
  busy(true);
  run(20000);
  busy(false);
  run(PTT_TIME + SLACK);
  TEST_ASSERT_FALSE(transmitting());
  run(MAX_PTT_DOWN_TIME);
  TEST_ASSERT_FALSE(transmitting());
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_no_beacon_before_the_interval);
  RUN_TEST(test_long_beacon_when_idle);
  RUN_TEST(test_short_beacon_during_a_qso);
  RUN_TEST(test_keys_for_the_whole_beacon_then_releases);
  RUN_TEST(test_next_beacon_comes_one_interval_after_the_last_ended);
  RUN_TEST(test_gives_up_if_the_player_does_not_start);
  RUN_TEST(test_stops_a_beacon_that_plays_too_long);
  RUN_TEST(test_skips_beacons_if_the_player_did_not_answer_at_boot);
  RUN_TEST(test_still_relays_users_if_the_player_did_not_answer);
  RUN_TEST(test_beacon_during_an_over_does_not_extend_the_time_out);
  RUN_TEST(test_cut_off_user_stays_cut_off_after_a_beacon);
  return UNITY_END();
}
