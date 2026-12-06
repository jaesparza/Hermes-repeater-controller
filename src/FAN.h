#ifndef FAN_H
#define FAN_H

#include "AbstractTimer.h"

// Fan output (active high) that keeps running for a while after TX ends.
class FAN : public AbstractTimer
{
  public:
    FAN(int pin, unsigned long extraTime);
    void on();
    void requestOff();  // Switch off after the run-on time
    void triggered();   // ISR: run-on time elapsed

  private:
    void off();
    int _pin;
    volatile bool _fanOn;
    volatile bool _releaseRequested;
};

#endif
