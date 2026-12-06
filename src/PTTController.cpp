#include "PTTController.h"
#include "Repeater.h"

PTTController::PTTController(PTT * ptt, QSOin * qsoIn, FAN * fan, unsigned long timeMax) {
  _ptt = ptt;
  _qsoIn = qsoIn;
  _fan = fan;
  _updateInterval = timeMax;
  _state = MODE_IDLE;
  _timedOut = false;
  _external = false;
}

void PTTController::externalPTTrequest() {
  _external = true;
}

void PTTController::externalPTTrelease() {
  _external = false;
}

void PTTController::triggered() {
  _timedOut = true;
}

void PTTController::runSTM() {
  bool qso = (_qsoIn->getState() == QSO_ACTIVE);

  switch (_state) {
    case MODE_IDLE:
      if (qso) {
        _timedOut = false;
        arm(); // Start the TX time-out
        _state = MODE_TX;
        LOG("PTT: TX");
      }
      break;
    case MODE_TX:
      if (!qso) {
        stop();
        _state = MODE_IDLE;
        LOG("PTT: idle");
      } else if (_timedOut) {
        _state = MODE_HOLDING;
        LOG("PTT: time-out, holding");
      }
      break;
    case MODE_HOLDING:
      if (!qso) { // As soon as the offender stops TX, go back to IDLE
        _state = MODE_IDLE;
        LOG("PTT: idle");
      }
      break;
  }

  if (_state == MODE_TX || _external) {
    _ptt->tx();
    _fan->on();
  } else {
    _ptt->requestRelease();
    _fan->requestOff();
  }
}
