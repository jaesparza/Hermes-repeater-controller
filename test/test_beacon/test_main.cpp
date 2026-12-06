// Beacon: wrapper around the DFPlayer Mini (faked in fake_dfplayer.cpp).
#include <unity.h>
#include "Arduino.h"
#include "FakeDFPlayer.h"
#include "Beacon.h"

void setUp()
{
  fake::reset();
  fake::resetDFPlayer();
}
void tearDown() {}

void test_not_ready_before_init()
{
  Beacon b;
  TEST_ASSERT_FALSE(b.isReady());
}

void test_init_sets_up_the_player()
{
  Beacon b;
  TEST_ASSERT_TRUE(b.init());
  TEST_ASSERT_TRUE(b.isReady());
  TEST_ASSERT_EQUAL(1, fake::dfplayer.beginCalls);
  TEST_ASSERT_EQUAL(20, fake::dfplayer.volume);
  TEST_ASSERT_EQUAL(DFPLAYER_EQ_NORMAL, fake::dfplayer.eq);
}

void test_init_reports_a_missing_player_and_carries_on()
{
  fake::dfplayer.beginResult = false;
  Beacon b;
  TEST_ASSERT_FALSE(b.init());
  TEST_ASSERT_FALSE(b.isReady());
  TEST_ASSERT_EQUAL(-1, fake::dfplayer.volume);
  TEST_ASSERT_TRUE(fake::logged("DFPlayer not answering: check the wiring and the SD card. Beacons disabled."));
}

void test_play_short_plays_the_short_beacon_track()
{
  Beacon b;
  b.init();
  b.playShort();
  TEST_ASSERT_EQUAL(SHORT_BEACON_NUMBER, fake::dfplayer.lastPlayed);
  TEST_ASSERT_EQUAL(3, fake::dfplayer.lastPlayed);
}

void test_play_long_plays_the_long_beacon_track()
{
  Beacon b;
  b.init();
  b.playLong();
  TEST_ASSERT_EQUAL(LONG_BEACON_NUMBER, fake::dfplayer.lastPlayed);
  TEST_ASSERT_EQUAL(1, fake::dfplayer.lastPlayed);
}

void test_stop_stops_the_player()
{
  Beacon b;
  b.init();
  b.stop();
  TEST_ASSERT_EQUAL(1, fake::dfplayer.stopCalls);
}

void test_is_playing_follows_the_busy_pin()
{
  Beacon b;
  fake::setPin(IRQ_BEACON, HIGH);
  TEST_ASSERT_FALSE(b.isPlaying());
  fake::setPin(IRQ_BEACON, LOW);
  TEST_ASSERT_TRUE(b.isPlaying());
}

int main(int, char **)
{
  UNITY_BEGIN();
  RUN_TEST(test_not_ready_before_init);
  RUN_TEST(test_init_sets_up_the_player);
  RUN_TEST(test_init_reports_a_missing_player_and_carries_on);
  RUN_TEST(test_play_short_plays_the_short_beacon_track);
  RUN_TEST(test_play_long_plays_the_long_beacon_track);
  RUN_TEST(test_stop_stops_the_player);
  RUN_TEST(test_is_playing_follows_the_busy_pin);
  return UNITY_END();
}
