

#include "Timed.h"
#include "Arduino.h"

void Timed::on(void) {
  digitalWrite(_pin, 1);
  state = 1;
}

void Timed::off() {
  digitalWrite(_pin, 0);
  state = 0;
}

void Timed::triggered() {
    toggle();
}

void Timed::toggle(void) {
  if (state == 1) off(); else on();
}

Timed::Timed(int pin, int interval) {
  _pin = pin;
  pinMode(_pin, OUTPUT);
  updateInterval = interval;
  previousMillis = 0;
}
