#include "QSOin.h"

QSOin::QSOin(int pin, unsigned long debounceTime) {
  _pin = pin;
  _debounceTime = debounceTime;
  _stableState = !QSO_ACTIVE;
  _lastRaw = !QSO_ACTIVE;
  _lastChange = 0;
}

int QSOin::getState() {
  int raw = digitalRead(_pin);
  unsigned long now = millis();

  if (raw != _lastRaw) {
    _lastRaw = raw;
    _lastChange = now;
  } else if (raw != _stableState && (now - _lastChange) >= _debounceTime) {
    _stableState = raw;
  }
  return _stableState;
}
