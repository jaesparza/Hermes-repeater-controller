

#include "AbstractTimer.h"
#include "Arduino.h"

void AbstractTimer::update(unsigned long nowMillis) {
  if (previousMillis == 0) { previousMillis = nowMillis; Serial.println("Millis reseted");}
  if (((nowMillis - previousMillis) > _updateInterval) && (_active == 1)) {
    Serial.println("Current value of millis is: ");
    Serial.println(nowMillis);
    Serial.print("Value of previousMillis: ");
    Serial.println(previousMillis);
    Serial.print("Current interval is: ");
    Serial.println(_updateInterval);
    previousMillis = nowMillis;
    //cli(); // disable interrupts
    triggered();
    stop();
    //sei(); // enable interrupts
  }
}

void AbstractTimer::resetTimer() {
  stop();
  arm();
}

void AbstractTimer::arm() {
  _active = 1;
  previousMillis = 0;
}

void AbstractTimer::stop() {
  _active = 0;
  stopActions();
}
