

#include "AbstractTimer.h"

void AbstractTimer::update(unsigned long nowMillis) {
  if ((nowMillis - previousMillis) > updateInterval) {
    previousMillis = nowMillis;
    triggered();
  }
}
