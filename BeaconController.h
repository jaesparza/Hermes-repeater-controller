
#ifndef BEACON_CONTROLLER
#define BEACON_CONTROLLER

#include <util/atomic.h>
#include "AbstractTimer.h"
#include "Beacon.h"

#define BEACON_IDLE_ST   0
#define BEACON_TX_ST     1


class BeaconController : public AbstractTimer
{
   public:
    BeaconController(int updateInterval,Beacon * b);
    void runSTM();

    volatile byte _state; // FIXME: shall this be volatile??

  private:
    void triggered();
    void stopActions();
    Beacon * _beacon;
    bool printed = false;

 
};

#endif
