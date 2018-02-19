

#include "BeaconController.h"


void BeaconController::triggered() {
  // cli();
  Serial.println("Beacon timer expired: ");

  //_beacon->setState(BEACON_SENDING); // <--- FIXME Shaky over here... Consider disabling IRQ
  _beacon->playShort();
  
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
  {
    _state = BEACON_TX_ST;
  }
   Serial.print(_state);
  //sei();
}

void BeaconController::stopActions() {
  //arm();
  Serial.println("Beacon timer re-armed");
}

void BeaconController::runSTM() {
  
  byte myState;
  
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) // variable being changed from an interrupt context, so, be atomic
  {
    myState = _state;
  }

  switch(myState) {
    case BEACON_IDLE_ST:
        Serial.println("## IDLE");
    break;
    case BEACON_TX_ST:
        Serial.print("## SENDING");
    break;
  } 
}
    
BeaconController::BeaconController(int updateInterval, Beacon * b) 
{
  _updateInterval = updateInterval;
  _beacon = b;
  _state = BEACON_IDLE_ST;
}

