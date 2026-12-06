// Helpers to simulate the firmware's timing in the native unit tests.
#ifndef SIM_H
#define SIM_H

#include <initializer_list>
#include "Arduino.h"
#include "AbstractTimer.h"

// One tick of the 1 ms timer interrupt: the clock moves on 1 ms, then each
// timer's update() runs, as ISR(TIMER0_COMPA_vect) in RepeaterControl.ino does.
inline void isrTick(std::initializer_list<AbstractTimer *> timers)
{
  fake::advanceMillis(1);
  unsigned long now = millis();
  for (AbstractTimer * t : timers) {
    t->update(now);
  }
}

#endif // SIM_H
