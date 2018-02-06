

#include "PTT.h"
#include "Arduino.h"

void PTT::tx()
{
  digitalWrite(_pin, 1);
}

void PTT::release()
{
  digitalWrite(_pin, 0);
}

void PTT::triggered() {
  release();
}

PTT::PTT(int pin, int releaseDelay)
{
  _pin = pin;
  _releaseDelay = releaseDelay;
}
