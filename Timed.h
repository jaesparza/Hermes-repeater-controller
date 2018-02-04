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


private:
  int _pin;
  int state;

};

#endif
