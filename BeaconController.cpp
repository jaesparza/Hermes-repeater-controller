

#include "BeaconController.h"

void BeaconController::triggered() {

  Serial.println("Beacon timer expired: ");

   //_beacon->setState(BEACON_SENDING); // This should probably be a private method and have it invoked via wrapper to send beacon, e.g. send(short) or send(long)

   // Determine if there is a QSO on-going or not
 
   if (_qsoIn->getState() == QSO_ACTIVE) {   // If there is QSO
       //   -> maintain PTT 
       _pttController->externalPTTrequest();
       //   -> launch short beacon
       _beacon->playShort();
  }
  else {    // If there is no QSO 
       //   -> request and hold PTT until the beacon has been launched completely 
       _pttController->externalPTTrequest();
      //   -> launch long beacon
      _beacon->playLong();
  }

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    _state = BEACON_TX_ST;
  }
}

void BeaconController::init() {
  _state = BEACON_IDLE_ST;
  arm();
}

void BeaconController::stopActions() {}

void BeaconController::runSTM() {
  switch(_state) {
    case BEACON_IDLE_ST:
      startedTx = false;
        if (printed == false) {
        Serial.print("## Idle");
          printed = true;
          _pttController->externalPTTrelease();
        }
    break;
    case BEACON_TX_ST:
        printed = false;
        if (startedTx == false) {
          delay(100);
          Serial.print("## Initial TX delay");
          startedTx= true;
        }
        Serial.println("Beacon on TX");
        if (_beacon->getState() == BEACON_SENDING)
        {
          Serial.println("## SENDING");
        }
        else
        {
          Serial.println("TX done moving on to idle");
          Serial.print(millis());
          _state = BEACON_IDLE_ST;
          arm();
         }
    break;
  } 
}
    
BeaconController::BeaconController(int updateInterval, Beacon * b, QSOin * in, PTTController * pttController) 
{
  _updateInterval = updateInterval;
  _beacon = b;
  _state = BEACON_IDLE_ST;
  _qsoIn = in;
  _pttController = pttController;
}

