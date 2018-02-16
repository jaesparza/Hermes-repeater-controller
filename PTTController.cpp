

#include "PTTController.h"

PTTController::PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan) {
  _ptt = ptt;
  _qsoIn = qsoIn;
  _fan = fan;
}

void PTTController::runSTM() {
  if (_qsoIn->getState() == QSO_ACTIVE) {
    _ptt->tx();
    _fan->on();
  }
  else {
    _ptt->requestRelease();
    _fan->requestOff();
  } 
}

