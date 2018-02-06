

#include "AbstractTimer.h"

void AbstractTimer::update(unsigned long nowMillis) {
  if (((nowMillis - previousMillis) > updateInterval) && (_active == 1)) {
    previousMillis = nowMillis;
    triggered();
  }
}

void AbstractTimer::arm() {
  _active = 1;
}

void AbstractTimer::stop() {
  _active = 0;
  stopActions();
}
