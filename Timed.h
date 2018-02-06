#ifndef TIMED_H
#define TIMED_H

#include "AbstractTimer.h"

class Timed : public AbstractTimer
{
public:
  Timed(int pin,int interval);
  void off();
  void on(void);
  void triggered();
  void toggle(void);
  void stopActions();


private:
  int _pin;
  int _state;
  int count = 0;

};

#endif
