
#include "Timed.h"
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"

volatile unsigned long currentMillis;

#define LED1 13
#define INTERVAL1 2000
#define QSO_IN 11
#define FAN_OUT   12
#define FAN_TIME 5000

QSOin inQSO(QSO_IN);
PTT ptt(LED1,INTERVAL1);
FAN fan(FAN_OUT, FAN_TIME);

void setup() {
  OCR0A = 0xAF;
  TIMSK0 |= _BV(OCIE0A);

  pinMode(LED1, OUTPUT);
  pinMode(QSO_IN, INPUT);
  pinMode(FAN_OUT, OUTPUT);

  Serial.begin(9600);
  Serial.println("Started");
  ptt.release();
  fan.off();
}

void loop() {
  
  if (inQSO.getState()== 0) {
    ptt.tx();
    fan.on();  
  }
  else {
    ptt.requestRelease();
    fan.requestOff();
  }
}

// ISR generated every millisecond 
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
  ptt.update(currentMillis);
  fan.update(currentMillis);
} 
