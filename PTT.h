#ifndef PTT_H
#define PTT_H

#include "AbstractTimer.h"

#define RELEASE_REQUESTED 1

#define STATE_RX 0
#define STATE_TX 1


class PTT : public AbstractTimer
{
public:
  PTT(int pin, int releaseDelay);
  void release();
  void tx();
  void triggered();
  void requestRelease();
  void stopActions();


private:
  int _pin;
  int _releaseDelay;
  int _releasing;
  int _state;
  int _releaseRequested;

};

#endif
