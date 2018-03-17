
#ifndef BEACON_CONTROLLER
#define BEACON_CONTROLLER

#include <util/atomic.h>
#include "AbstractTimer.h"
#include "Beacon.h"
#include "QSOin.h"
#include "PTTController.h"

#define BEACON_IDLE_ST   0
#define BEACON_TX_ST     1


class BeaconController : public AbstractTimer
{
   public:
    BeaconController(unsigned long updateInterval,Beacon * b, QSOin * in, PTTController * pttController);
    void runSTM();
    volatile byte _state;
    void init();

  private:
    void triggered();
    void stopActions();
    Beacon * _beacon;
    QSOin *  _qsoIn;
    PTTController * _pttController;
    bool printed = false;
    bool startedTx = false;
};

#endif
