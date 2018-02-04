
#include "Timed.h"

volatile unsigned long currentMillis;

void setup() {
  OCR0A = 0xAF;
  TIMSK0 |= _BV(OCIE0A);

}

Timed t(13);

void loop() {
  // put your main code here, to run repeatedly:
  t.update(currentMillis);
}

// Interrupt is called once a millisecond, 
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
} 
