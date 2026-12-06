// Host-side stand-in for SoftwareSerial, for the native unit tests only.
#ifndef FAKE_SOFTWARE_SERIAL_H
#define FAKE_SOFTWARE_SERIAL_H

#include "Arduino.h"

class SoftwareSerial : public Stream
{
public:
  SoftwareSerial(uint8_t rx, uint8_t tx) : rxPin(rx), txPin(tx), baud(0) {}
  void begin(long speed) { baud = speed; }
  uint8_t rxPin;
  uint8_t txPin;
  long baud;
};

#endif // FAKE_SOFTWARE_SERIAL_H
