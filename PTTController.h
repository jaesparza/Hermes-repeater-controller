#ifndef PTT_CONTROLLER
#define PTT_CONTROLLER

#include "AbstractTimer.h"
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"



#define MODE_IDLE     0
#define MODE_TX       1
#define MODE_HOLDING  2

class PTTController : public AbstractTimer 
{
public:

  PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan,int timeMax);

  void runSTM();
  void triggered();
  void stopActions();

private:
  PTT * _ptt;
  QSOin * _qsoIn;
  FAN * _fan;
  int _state;
};
#endif
