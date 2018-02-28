

#include "Beacon.h"

Beacon::Beacon()
{
  _softSerial = new SoftwareSerial(SOFT_RX,SOFT_TX);  
}

void Beacon::init()
{
  _softSerial->begin(9600);
  _dfPlayer = new DFRobotDFPlayerMini();
  
  if(!_dfPlayer->begin(*_softSerial)) {  //Use softwareSerial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    
    while(true); // Remove from production code, if this fails when the repeater is in the field, the system bricks...
  }
  
  _dfPlayer->EQ(DFPLAYER_EQ_NORMAL);
  _dfPlayer->volume(20);  //Set volume value. From 0 to 30

//  attachInterrupt(digitalPinToInterrupt(IRQ_BEACON), Beacon::beaconISR, RISING);
}


void Beacon::setState(int s)
{
  _sent = s;  
}

int Beacon::getState()
{
  _sent = digitalRead(IRQ_BEACON);
  Serial.println("##Beacon state: ");
  Serial.print(_sent);
  Serial.print("##");
  return _sent;
}

void Beacon::playShort()
{
  _dfPlayer->play(SHORT_BEACON_NUMBER);  
}

void Beacon::playLong()
{
  _dfPlayer->play(LONG_BEACON_NUMBER);    
}
