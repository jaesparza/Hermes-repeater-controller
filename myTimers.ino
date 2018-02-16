
#include "Timed.h"
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"

#include "PTTController.h"

volatile unsigned long currentMillis;

#define LED1 13
#define INTERVAL1 2000
#define QSO_IN 11
#define FAN_OUT   12
#define FAN_TIME 5000

//#define REPEATER_IDLE 0
//#define REPEATER_TX   1

QSOin inQSO(QSO_IN);
PTT ptt(LED1,INTERVAL1);
FAN fan(FAN_OUT, FAN_TIME);

PTTController pttControl(&ptt,&inQSO,&fan);

int state;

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
//  state = REPEATER_IDLE;
}

void loop() {
  pttControl.runSTM();  
}

// ISR generated every millisecond 
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
  ptt.update(currentMillis);
  fan.update(currentMillis);
  pttControl.update(currentMillis);
} 
