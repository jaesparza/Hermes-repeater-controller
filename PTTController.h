#ifndef PTT_CONTROLLER
#define PTT_CONTROLLER

#include "AbstractTimer.h"
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"

#define MODE_IDLE       0
#define MODE_TX         1
#define MODE_HOLDING    2
#define MODE_BEACON_TX  3

#define EXTERNAL_RELEASED  4
#define EXTERNAL_REQUESTED 5

class PTTController : public AbstractTimer 
{
public:

  PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan,int timeMax);

  void runSTM();
  void triggered();
  void stopActions();
  void externalPTTrequest();
  void externalPTTrelease();

private:
  PTT * _ptt;
  QSOin * _qsoIn;
  FAN * _fan;
  volatile int _state;
  int _externalRequested;
};
#endif
