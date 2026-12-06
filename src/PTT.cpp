#include "PTT.h"
#include "Arduino.h"

PTT::PTT(int pin, unsigned long releaseDelay)
{
  _pin = pin;
  _updateInterval = releaseDelay;
  release();
}

void PTT::tx()
{
  stop(); // Cancel a pending release first so the ISR cannot undo this
  digitalWrite(_pin, LOW);
  _transmitting = true;
  _releaseRequested = false;
}

void PTT::requestRelease()
{
  if (_transmitting && !_releaseRequested) {
    _releaseRequested = true;
    arm();
  }
}

void PTT::release()
{
  digitalWrite(_pin, HIGH);
  _transmitting = false;
  _releaseRequested = false;
}

void PTT::triggered() {
  release();
}
