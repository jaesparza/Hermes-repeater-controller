
#include "PTTController.h"

PTTController::PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan, int timeMax) {
    _ptt = ptt;
    _qsoIn = qsoIn;
    _fan = fan;
    _updateInterval = timeMax;
    _state = 0;
    _externalRequested = EXTERNAL_RELEASED;
}

void PTTController::externalPTTrequest() {
    _state = EXTERNAL_REQUESTED;
}

void PTTController::runSTM() {
  Serial.println("STATE PTT is: ");
  Serial.print(_state);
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
    case EXTERNAL_REQUESTED:
        stop(); // stop the max PTT down time
        _ptt->tx();
        _fan->on();
    break;
  }
}

void PTTController::triggered() {
  _state = MODE_HOLDING;
}

void PTTController::externalPTTrelease() {
  _state = MODE_IDLE;
  arm();
}

void PTTController::stopActions() {
}

