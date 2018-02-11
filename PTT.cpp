

#include "PTT.h"
#include "Arduino.h"


void PTT::tx()
{
  digitalWrite(_pin, LOW);
  _state = 1;
}

void PTT::requestRelease()
{
  if (_state == 1) { // if the system is in tx
    if (_releaseRequested == 0) {
      arm();
      _releaseRequested = 1;
    }
  }
}

void PTT::release()
{
  digitalWrite(_pin, HIGH);
  _releaseRequested = 0;
  _state = 0;
  Serial.println("Released");
}

void PTT::triggered() {
  release();
  Serial.println("Trigger called");
}

PTT::PTT(int pin, int releaseDelay)
{
  _pin = pin;
  _updateInterval = releaseDelay;
  _releaseRequested = 0;
  _state = 0;
}

void PTT::stopActions() {

}
