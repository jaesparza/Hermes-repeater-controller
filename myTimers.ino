
/*
 * HERMES Repeater controller
 * Minimal repeater controller with the following features:
 *   - PTT control: Switch radio in TX mode if COR relay is activated.
 *   - FAN control: Swithc FAN on for a period of time once radio is activated in TX:
 *   - Dual Beacon control: Launches either short or long beacon depending if QSO is on-going or not.
 * 
 * Developed in Cpp for the Arduino platform. Fits and works well in the smallest 8-bit MCU of the family (Atmega168)
 * 
 * Author:  José A. E. Isasa - jaesparza@gmail.com
 *          OZ/EA2ECV 
 *          
 * Developed for the repeater section of Union de Radioaficionados Españoles - Zaragoza branch
 *
 *
 */

// HAL classes
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"
#include "Beacon.h"

// Control classes with the control STate Machines (STM)
#include "PTTController.h"
#include "BeaconController.h"


// Configure the pins as used
#define PTT_OUT       13
#define QSO_IN        11
#define FAN_OUT       12
#define IRQ_BEACON     2

// Timeouts
#define PTT_TIME 2000
#define FAN_TIME 5000
#define BEACON_TIME 5000



volatile unsigned long currentMillis;

QSOin inQSO(QSO_IN);
PTT ptt(PTT_OUT,PTT_TIME);
FAN fan(FAN_OUT, FAN_TIME);
PTTController pttControl(&ptt,&inQSO,&fan);

Beacon * myBeacon;
BeaconController * beaconController;

void setup() {

  OCR0A = 0xAF;
  TIMSK0 |= _BV(OCIE0A);

  pinMode(PTT_OUT, OUTPUT);
  pinMode(QSO_IN, INPUT);
  pinMode(FAN_OUT, OUTPUT);

  Serial.begin(9600);
  Serial.println("Repeater Starting");
  ptt.release();
  fan.off();


  myBeacon = new Beacon();
  myBeacon->init();
  delay(2000); // Give some time to complete the initialization (Needed!)

  beaconController = new BeaconController(BEACON_TIME,myBeacon);
  beaconController->arm();
}

void loop() {
  // Run the control state machines
  pttControl.runSTM();
}

// ISR generated every millisecond 
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
  ptt.update(currentMillis);
  fan.update(currentMillis);
  pttControl.update(currentMillis);
  beaconController->update(currentMillis);
} 
