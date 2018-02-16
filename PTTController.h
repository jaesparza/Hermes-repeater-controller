#ifndef PTT_CONTROLLER
#define PTT_CONTROLLER

#include "AbstractTimer.h"
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"


class PTTController //: public AbstractTimer 
{
public:

  PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan);

  void runSTM();

private:
  PTT * _ptt;
  QSOin * _qsoIn;
  FAN * _fan;
};
#endif
