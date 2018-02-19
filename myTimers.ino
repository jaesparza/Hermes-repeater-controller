
#include "Timed.h"

#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"
#include "PTTController.h"

#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

#define LED1 13
#define INTERVAL1 2000
#define QSO_IN 11
#define FAN_OUT   12
#define FAN_TIME 5000

#define IRQ_BEACON 2


SoftwareSerial mySoftwareSerial(8, 9); // RX, TX
DFRobotDFPlayerMini beacon;

volatile unsigned long currentMillis;
//#define REPEATER_IDLE 0
//#define REPEATER_TX   1

QSOin inQSO(QSO_IN);
PTT ptt(LED1,INTERVAL1);
FAN fan(FAN_OUT, FAN_TIME);
PTTController pttControl(&ptt,&inQSO,&fan);

int state;

void setup() {


  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));

  mySoftwareSerial.begin(9600);
  
  if (!beacon.begin(mySoftwareSerial)) {  //Use softwareSerial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while(true);
  }
  Serial.println(F("DFPlayer Mini online."));
  
  beacon.EQ(DFPLAYER_EQ_NORMAL);
  beacon.volume(20);  //Set volume value. From 0 to 30
  beacon.play(3);

  delay(4000);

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
