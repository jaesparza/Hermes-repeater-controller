#include "BeaconController.h"
#include "Repeater.h"

BeaconController::BeaconController(unsigned long updateInterval, Beacon * b, QSOin * in, PTTController * pttController)
{
  _updateInterval = updateInterval;
  _beacon = b;
  _qsoIn = in;
  _pttController = pttController;
  _state = BEACON_IDLE_ST;
  _stateStart = 0;
}

void BeaconController::init() {
  _state = BEACON_IDLE_ST;
  arm();
}

void BeaconController::triggered() {
  // Interrupt context: only flag the beacon, runSTM() starts it.
  if (_state == BEACON_IDLE_ST) {
    _state = BEACON_START_ST;
  }
}

void BeaconController::finish() {
  _pttController->externalPTTrelease();
  _state = BEACON_IDLE_ST;
  arm(); // Next beacon
}

void BeaconController::runSTM() {
  switch (_state) {
    case BEACON_IDLE_ST:
      break;

    case BEACON_START_ST:
      if (!_beacon->isReady()) {
        LOG("Beacon: player not ready, skipped");
        _state = BEACON_IDLE_ST;
        arm();
        break;
      }
      _pttController->externalPTTrequest();
      if (_qsoIn->getState() == QSO_ACTIVE) {
        LOG("Beacon: short");
        _beacon->playShort();
      } else {
        LOG("Beacon: long");
        _beacon->playLong();
      }
      _stateStart = millis();
      _state = BEACON_WAIT_BUSY_ST;
      break;

    case BEACON_WAIT_BUSY_ST:
      if (_beacon->isPlaying()) {
        _state = BEACON_PLAYING_ST;
      } else if (millis() - _stateStart > BEACON_START_TIMEOUT) {
        LOG("Beacon: player did not start");
        finish();
      }
      break;

    case BEACON_PLAYING_ST:
      if (!_beacon->isPlaying()) {
        LOG("Beacon: done");
        finish();
      } else if (millis() - _stateStart > BEACON_MAX_TIME) {
        LOG("Beacon: too long, stopped");
        _beacon->stop();
        finish();
      }
      break;
  }
}
