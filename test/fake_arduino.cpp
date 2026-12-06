// Fake Arduino core for the native unit tests. Built with every test suite
// (PlatformIO builds the .cpp files in the root of test/).
#include "Arduino.h"

FakeSerial Serial;

namespace {
unsigned long g_now = 0;
int g_level[fake::NUM_PINS];
int g_mode[fake::NUM_PINS];
} // namespace

unsigned long millis() { return g_now; }

void delay(unsigned long ms) { g_now += ms; }

void pinMode(uint8_t pin, uint8_t mode)
{
  if (pin < fake::NUM_PINS) g_mode[pin] = mode;
}

void digitalWrite(uint8_t pin, uint8_t level)
{
  if (pin < fake::NUM_PINS) g_level[pin] = level ? HIGH : LOW;
}

int digitalRead(uint8_t pin)
{
  return pin < fake::NUM_PINS ? g_level[pin] : LOW;
}

namespace fake {

void reset()
{
  g_now = 0;
  for (uint8_t i = 0; i < NUM_PINS; i++) {
    g_level[i] = HIGH;
    g_mode[i] = INPUT;
  }
  Serial.lines.clear();
}

void setMillis(unsigned long now) { g_now = now; }

void advanceMillis(unsigned long ms) { g_now += ms; }

void setPin(uint8_t pin, int level)
{
  if (pin < NUM_PINS) g_level[pin] = level ? HIGH : LOW;
}

int pinLevel(uint8_t pin) { return digitalRead(pin); }

int modeOf(uint8_t pin) { return pin < NUM_PINS ? g_mode[pin] : INPUT; }

bool logged(const char * line)
{
  for (size_t i = 0; i < Serial.lines.size(); i++) {
    if (Serial.lines[i] == line) return true;
  }
  return false;
}

} // namespace fake
