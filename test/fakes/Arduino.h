// Host-side stand-in for the Arduino core, for the native unit tests only.
// The firmware sources include "Arduino.h"; on the native test build this
// header is found first (see build_flags in platformio.ini).
//
// Time and pins are simulated: tests set the clock and input levels through
// the fake:: functions below and read back what the firmware wrote.
#ifndef FAKE_ARDUINO_H
#define FAKE_ARDUINO_H

#include <stdint.h>
#include <stddef.h>
#include <string>
#include <vector>

#define HIGH 0x1
#define LOW  0x0

#define INPUT        0x0
#define OUTPUT       0x1
#define INPUT_PULLUP 0x2

typedef uint8_t byte;

unsigned long millis();
void delay(unsigned long ms);
void pinMode(uint8_t pin, uint8_t mode);
void digitalWrite(uint8_t pin, uint8_t level);
int digitalRead(uint8_t pin);

// Strings live in RAM on the host, so F() is a no-op.
#define F(s) (s)

class Stream
{
public:
  virtual ~Stream() {}
};

// Serial records every line printed, so tests can check the log.
class FakeSerial
{
public:
  void begin(unsigned long) {}
  void println(const char * line) { lines.push_back(line); }
  std::vector<std::string> lines;
};

extern FakeSerial Serial;

namespace fake {

const uint8_t NUM_PINS = 32;

// Back to time 0, every pin HIGH (as if pulled up), log cleared.
void reset();

void setMillis(unsigned long now);
void advanceMillis(unsigned long ms);

// Drive an input pin, e.g. the COR or the DFPlayer BUSY line.
void setPin(uint8_t pin, int level);
// Level last written to a pin by the firmware (or set with setPin()).
int pinLevel(uint8_t pin);
int modeOf(uint8_t pin);  // Mode last set with pinMode()

// True if the log contains this exact line.
bool logged(const char * line);

} // namespace fake

#endif // FAKE_ARDUINO_H
