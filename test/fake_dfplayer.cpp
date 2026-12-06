// Fake DFRobotDFPlayerMini for the native unit tests: implements the methods
// Beacon uses against the real library header, and records the calls.
// The real library (src/libraries/DFRobotPlayer) is not built for native.
#include "../src/libraries/DFRobotPlayer/DFRobotDFPlayerMini.h"
#include "FakeDFPlayer.h"

namespace fake {

DFPlayerState dfplayer;

void resetDFPlayer()
{
  dfplayer.beginResult = true;
  dfplayer.beginCalls = 0;
  dfplayer.volume = -1;
  dfplayer.eq = -1;
  dfplayer.lastPlayed = -1;
  dfplayer.playCalls = 0;
  dfplayer.stopCalls = 0;
}

} // namespace fake

bool DFRobotDFPlayerMini::begin(Stream & stream, bool, bool)
{
  _serial = &stream;
  fake::dfplayer.beginCalls++;
  return fake::dfplayer.beginResult;
}

void DFRobotDFPlayerMini::volume(uint8_t volume) { fake::dfplayer.volume = volume; }

void DFRobotDFPlayerMini::EQ(uint8_t eq) { fake::dfplayer.eq = eq; }

void DFRobotDFPlayerMini::play(int fileNumber)
{
  fake::dfplayer.lastPlayed = fileNumber;
  fake::dfplayer.playCalls++;
}

void DFRobotDFPlayerMini::stop() { fake::dfplayer.stopCalls++; }
