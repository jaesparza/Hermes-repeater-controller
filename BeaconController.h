
#ifndef BEACON_CONTROLLER
#define BEACON_CONTROLLER


#include "AbstractTimer.h"
#include "Beacon.h"

class BeaconController : public AbstractTimer
{
  public:
    void triggered();
    void stopActions();
    BeaconController(int updateInterval,Beacon * b);
    Beacon * _beacon;
};

#endif
