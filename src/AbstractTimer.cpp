#include "AbstractTimer.h"
#include "Arduino.h"

#include <util/atomic.h>

AbstractTimer::AbstractTimer()
  : _updateInterval(0), _previousMillis(0), _active(false)
{
}

// Called from the timer ISR, so interrupts are already disabled.
void AbstractTimer::update(unsigned long nowMillis) {
  if (_active && (nowMillis - _previousMillis) > _updateInterval) {
    _active = false;
    triggered();
  }
}

void AbstractTimer::arm() {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) // Shared with the ISR
  {
    if (!_active) {
      _previousMillis = millis();
      _active = true;
    }
  }
}

void AbstractTimer::stop() {
  _active = false;
}

bool AbstractTimer::isActive() {
  return _active;
}
