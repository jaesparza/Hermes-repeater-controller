#ifndef BEACON_H
#define BEACON_H

#include "Arduino.h"
#include "SoftwareSerial.h"
#include "./libraries/DFRobotPlayer/DFRobotDFPlayerMini.h"
#include "Repeater.h"

#define BEACON_SENDING        LOW  // DFPlayer BUSY is low while playing
#define SHORT_BEACON_NUMBER   3
#define LONG_BEACON_NUMBER    1

// DFPlayer Mini that plays the beacon audio. Call from loop() only.
class Beacon
{
  public :
    Beacon();
    bool init();       // false if the DFPlayer did not answer
    bool isReady();
    bool isPlaying();
    void playShort();
    void playLong();
    void stop();
  private:
    SoftwareSerial * _softSerial;
    DFRobotDFPlayerMini * _dfPlayer;
    bool _ready;
};

#endif
