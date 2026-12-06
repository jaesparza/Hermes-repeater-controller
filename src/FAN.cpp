#include "FAN.h"
#include "Arduino.h"

FAN::FAN(int pin, unsigned long extraTime) {
  _pin = pin;
  _updateInterval = extraTime;
  off();
}

void FAN::on() {
  stop(); // Cancel a pending switch-off first so the ISR cannot undo this
  digitalWrite(_pin, HIGH);
  _fanOn = true;
  _releaseRequested = false;
}

void FAN::requestOff() {
  if (_fanOn && !_releaseRequested) {
    _releaseRequested = true;
    arm();
  }
}

void FAN::off() {
  digitalWrite(_pin, LOW);
  _fanOn = false;
  _releaseRequested = false;
}

void FAN::triggered() {
  off();
}
