#ifndef FAN_H
#define FAN_H

#include "AbstractTimer.h"

class FAN : public AbstractTimer
{
  public:
    FAN(int pin, unsigned long extraTime);
    void on();
    void requestOff();
    void triggered();
    void stopActions();
    void off();
        
  private:
    int _releaseRequested;
    int _pin;  
    int _extraTime;
    int _fanState;
};

#endif

