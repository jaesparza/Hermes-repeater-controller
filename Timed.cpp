

#include "Timed.h"
#include "Arduino.h"

void Timed::on(void) {
  digitalWrite(_pin, HIGH);
  _state = 1;
}

void Timed::off() {
  digitalWrite(_pin, LOW);
  _state = 0;
}

void Timed::triggered() {
  if (count < 5) {
    toggle();
    count = count +1;
    Serial.println("counting");
    }
  else {
    stop();
    Serial.println("Stopped");
  }

}

void Timed::toggle(void) {
  if (_state == 1) off(); else on();
}

void Timed::stopActions() {
  off();
}

Timed::Timed(int pin, int interval) {
  _pin = pin;
  pinMode(_pin, OUTPUT);
  _updateInterval = interval;
  previousMillis = 0;
  _state = 0;
  count = 0;
}
