
#include "Timed.h"
#include "PTT.h"
#include "QSOin.h"

volatile unsigned long currentMillis;

#define LED1 13
#define INTERVAL1 2000
#define QSO_IN 11

QSOin inQSO(QSO_IN);
PTT ptt(LED1,INTERVAL1);



void setup() {
  OCR0A = 0xAF;
  TIMSK0 |= _BV(OCIE0A);

  pinMode(LED1, OUTPUT);
  pinMode(QSO_IN, INPUT);

  Serial.begin(9600);
  Serial.println("Started");
  ptt.release();
}


int status = 1;


void loop() {
  // put your main code here, to run repeatedly:
  //t.update(currentMillis);
  
  if (inQSO.getState()== 0) {
    ptt.tx();
  }
  else {
    ptt.requestRelease();
  }
}

// Interrupt is called once a millisecond, 
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
  ptt.update(currentMillis);
} 
