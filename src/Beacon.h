

#ifndef BEACON_H
#define BEACON_H

#include "Arduino.h"
#include "SoftwareSerial.h"
#include "./libraries/DFRobotPlayer/DFRobotDFPlayerMini.h"
#include "Repeater.h"

#define BEACON_SENDING        0 // Level High when the beacon is not sending
#define BEACON_NOT_SENDING    1
#define SHORT_BEACON_NUMBER   3
#define LONG_BEACON_NUMBER    1

class Beacon
{
  public :
    Beacon();
    void init();
    void playShort();
    void playLong();
    void setState(int s);
    int getState();
  private:
    SoftwareSerial * _softSerial;
    DFRobotDFPlayerMini * _dfPlayer;
    int _sent;
};

#endif
