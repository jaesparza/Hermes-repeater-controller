#include "QSOin.h"

int QSOin::getState() {
  return digitalRead(_pin);
}

QSOin::QSOin(int pin) {
  _pin = pin;
}
