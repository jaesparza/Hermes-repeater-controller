
#include "PTTController.h"

PTTController::PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan, int timeMax) {
  _ptt = ptt;
  _qsoIn = qsoIn;
  _fan = fan;
  _updateInterval = timeMax;
  _state = 0;
}

void PTTController::runSTM() {

  switch(_state) {
    case MODE_IDLE:
         _ptt->requestRelease();
         _fan->requestOff();
         stop(); // stop the max PTT down time
         
         if (_qsoIn->getState() == QSO_ACTIVE) { 
          _state = MODE_TX;
          }
    break;
    case MODE_TX:
        _ptt->tx();
        _fan->on();

        if (!(_qsoIn->getState() == QSO_ACTIVE)) { 
          _state = MODE_IDLE;
          }
        arm();
    break;
    case MODE_HOLDING: 
         _ptt->requestRelease();
         _fan->requestOff();

           if (!(_qsoIn->getState() == QSO_ACTIVE)) { // As soon as the offender stops TX, radio goes back to IDLE
            _state = MODE_IDLE;
          }
    break;
  }
}

void PTTController::triggered() {
   Serial.println("MAX PTT detected");
  _state = MODE_HOLDING;
}

void PTTController::stopActions() {
}
