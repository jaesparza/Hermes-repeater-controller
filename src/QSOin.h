#ifndef QSO_IN_H
#define QSO_IN_H

#include "Arduino.h"

#define QSO_ACTIVE LOW

// Debounced COR input. Call getState() from loop() only.
class QSOin
{
  public:
    QSOin(int pin, unsigned long debounceTime);
    int getState();  // QSO_ACTIVE or !QSO_ACTIVE
  private:
    int _pin;
    unsigned long _debounceTime;
    int _stableState;
    int _lastRaw;
    unsigned long _lastChange;
};

#endif
