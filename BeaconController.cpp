

#include "BeaconController.h"

void BeaconController::triggered() {
  Serial.println("Beacon timer expired");
  _beacon->playShort();
}

void BeaconController::stopActions() {
  arm();
  Serial.println("Beacon timer re-armed");
}

    
BeaconController::BeaconController(int updateInterval, Beacon * b) 
{
  _updateInterval = updateInterval;
  _beacon = b;
}

