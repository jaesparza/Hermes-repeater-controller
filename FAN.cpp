
#include "FAN.h"
#include "Arduino.h"

FAN::FAN(int pin, int extraTime) {
  _pin = pin;
  _updateInterval = extraTime;
  _releaseRequested = 0;
  _fanState = 0;

  this->off();
}

// Start the timer so the fan will stay on
void FAN::requestOff() { 
  if (_fanState == 1) {
    if (_releaseRequested == 0) { // Release not requested
        arm();    
        _releaseRequested =1;
        Serial.println("FAN Release has been requested");
    }
  }
}

void FAN::on() {
  digitalWrite(_pin, HIGH);
  _fanState = 1;
  _releaseRequested = 0;
  stop();
}

void FAN::off() {
  digitalWrite(_pin, LOW);
  _fanState = 0;
  _releaseRequested = 0;
}

void FAN::triggered() {
  Serial.println("FAN off triggered");
  off();
  _releaseRequested = 0;
}

void FAN::stopActions() {}

