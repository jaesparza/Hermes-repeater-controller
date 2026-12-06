#ifndef PTT_H
#define PTT_H

#include "AbstractTimer.h"

// PTT output (active low) with a hang time before it releases.
class PTT : public AbstractTimer
{
public:
  PTT(int pin, unsigned long releaseDelay);
  void tx();              // Key the transmitter now
  void requestRelease();  // Release after the hang time
  void triggered();       // ISR: hang time elapsed

private:
  void release();
  int _pin;
  volatile bool _transmitting;
  volatile bool _releaseRequested;
};

#endif
