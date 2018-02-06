#ifndef PTT_H
#define PTT_H

#include "AbstractTimer.h"

class PTT : public AbstractTimer
{
public:
  PTT(int pin, int releaseDelay);
  void release();
  void tx();
  void triggered();


private:
  int _pin;
  int _releaseDelay;

};

#endif
