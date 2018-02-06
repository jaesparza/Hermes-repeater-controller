
#include "Timed.h"
#include "PTT.h"

volatile unsigned long currentMillis;

#define LED1 13
#define INTERVAL1 1000

Timed t(LED1,INTERVAL1);

void setup() {
  OCR0A = 0xAF;
  TIMSK0 |= _BV(OCIE0A);

  Serial.begin(9600);
  Serial.println("Started");
  t.arm();

}


int status = 1;


void loop() {
  // put your main code here, to run repeatedly:
  //t.update(currentMillis);


    
}

// Interrupt is called once a millisecond, 
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
  t.update(currentMillis);
} 
