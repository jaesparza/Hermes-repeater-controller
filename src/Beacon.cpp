#include "Beacon.h"

Beacon::Beacon()
{
  _softSerial = new SoftwareSerial(SOFT_RX, SOFT_TX);
  _dfPlayer = new DFRobotDFPlayerMini();
  _ready = false;
}

bool Beacon::init()
{
  _softSerial->begin(9600);

  if (!_dfPlayer->begin(*_softSerial)) {
    // Keep the repeater running without beacons rather than stopping here.
    LOG("DFPlayer not answering: check the wiring and the SD card. Beacons disabled.");
    _ready = false;
    return false;
  }

  _dfPlayer->EQ(DFPLAYER_EQ_NORMAL);
  _dfPlayer->volume(20);  // From 0 to 30
  _ready = true;
  return true;
}

bool Beacon::isReady()
{
  return _ready;
}

bool Beacon::isPlaying()
{
  return digitalRead(IRQ_BEACON) == BEACON_SENDING;
}

void Beacon::playShort()
{
  _dfPlayer->play(SHORT_BEACON_NUMBER);
}

void Beacon::playLong()
{
  _dfPlayer->play(LONG_BEACON_NUMBER);
}

void Beacon::stop()
{
  _dfPlayer->stop();
}
