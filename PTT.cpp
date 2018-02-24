

#include "PTT.h"
#include "Arduino.h"


void PTT::tx()
{
  digitalWrite(_pin, LOW);
  _state = STATE_TX;
  _releaseRequested = 0;
  stop();
}

void PTT::requestRelease()
{
  if (_state == STATE_TX) { // if the system is in tx
    if (_releaseRequested == !RELEASE_REQUESTED) {
      arm();
      _releaseRequested = RELEASE_REQUESTED;
    }
  }
}

void PTT::release()
{
  digitalWrite(_pin, HIGH);
  _releaseRequested = !RELEASE_REQUESTED;
  _state = STATE_RX;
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
  _releaseRequested = !RELEASE_REQUESTED;
  _state = STATE_RX;

  this->release();
}

void PTT::stopActions() {

}
