

#include "AbstractTimer.h"
#include "Arduino.h"

#include <util/atomic.h>

void AbstractTimer::update(unsigned long nowMillis) {

 ATOMIC_BLOCK(ATOMIC_RESTORESTATE) // variable being changed from an interrupt context, so, be atomic
 {
  if (previousMillis == 0) { previousMillis = nowMillis; }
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
}

void AbstractTimer::resetTimer() {
  stop();
  arm();
}

void AbstractTimer::arm() {
  if (_active == 0) {
    previousMillis = 0; 
  }
  _active = 1;
}

void AbstractTimer::stop() {
  _active = 0;
  stopActions();
}
