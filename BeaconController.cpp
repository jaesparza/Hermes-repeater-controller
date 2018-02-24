

#include "BeaconController.h"

void BeaconController::triggered() {

  Serial.println("Beacon timer expired: ");

   _beacon->setState(BEACON_SENDING);
  _beacon->playShort();

  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    _state = 0;
   Serial.println("Transiting: ");
   Serial.print(millis());
   }
}

void BeaconController::stopActions() {}

void BeaconController::runSTM() {
  switch(_state) {
    case 1:
        if (printed == false) {
        Serial.print("## IDLE");
          printed = true;
        }
    break;
    case 0:
        printed = false;
        Serial.println("Beacon on TX");
        if (_beacon->getState() == 0)
        {
          Serial.println("## SENDING");
        }
        else
        {
          Serial.println("TX done moving on to idle");
          Serial.print(millis());
          _state = 1;
          arm();
         }
    break;
  } 
}
    
BeaconController::BeaconController(int updateInterval, Beacon * b) 
{
  _updateInterval = updateInterval;
  _beacon = b;
  _state = BEACON_IDLE_ST;
}

