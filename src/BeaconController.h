#ifndef BEACON_CONTROLLER
#define BEACON_CONTROLLER

#include "AbstractTimer.h"
#include "Beacon.h"
#include "QSOin.h"
#include "PTTController.h"

#define BEACON_IDLE_ST       0  // Waiting for the beacon timer
#define BEACON_START_ST      1  // Timer expired; start the beacon from loop()
#define BEACON_WAIT_BUSY_ST  2  // Playback requested; waiting for BUSY to go low
#define BEACON_PLAYING_ST    3  // Playing; waiting for BUSY to go high

// Plays a short beacon during a QSO, or a long one otherwise, every
// updateInterval. Playback is started from loop(), not from the timer ISR.
class BeaconController : public AbstractTimer
{
  public:
    BeaconController(unsigned long updateInterval, Beacon * b, QSOin * in, PTTController * pttController);
    void init();
    void runSTM();
    void triggered();  // ISR: time for the next beacon

  private:
    void finish();
    Beacon * _beacon;
    QSOin * _qsoIn;
    PTTController * _pttController;
    volatile byte _state;
    unsigned long _stateStart;
};

#endif
