#ifndef PTT_CONTROLLER
#define PTT_CONTROLLER

#include "AbstractTimer.h"
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"

enum PTTMode {
  MODE_IDLE,     // Nobody transmitting
  MODE_TX,       // Relaying a user
  MODE_HOLDING   // User exceeded the TX time-out; wait until they stop
};

// Relays the COR input to the PTT and fan, with a TX time-out.
// The timer measures how long the current user has been relayed.
// The beacon keys the PTT through externalPTTrequest(); that does not
// change the mode or the time-out, so a beacon never resets a user's
// time-out or lets a held user through.
class PTTController : public AbstractTimer
{
public:
  PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan, unsigned long timeMax);

  void runSTM();
  void triggered();           // ISR: TX time-out elapsed
  void externalPTTrequest();  // Key the PTT for the beacon
  void externalPTTrelease();

private:
  PTT * _ptt;
  QSOin * _qsoIn;
  FAN * _fan;
  PTTMode _state;
  volatile bool _timedOut;
  bool _external;
};
#endif
