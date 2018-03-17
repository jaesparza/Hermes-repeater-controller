

#include "AbstractTimer.h"
#include "Arduino.h"

#include <util/atomic.h>

void AbstractTimer::update(unsigned long nowMillis) {

 ATOMIC_BLOCK(ATOMIC_RESTORESTATE) // variable being changed from an interrupt context, so, be atomic
 {
  if (previousMillis == 0) { previousMillis = nowMillis; }
  if (((nowMillis - previousMillis) > _updateInterval) && (_active == 1)) {
    previousMillis = nowMillis;
    //cli(); // disable interrupts
    stop();
    triggered();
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
