
/**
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
 * */

// HAL classes
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"
#include "Beacon.h"

// Control classes with the control STate Machines (STM)
#include "PTTController.h"
#include "BeaconController.h"

#include <util/atomic.h>

// Configure the pins as used
#define PTT_OUT       13
#define QSO_IN        11
#define FAN_OUT       12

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

byte busyBeacon = false;

void setup() {
  pinMode(PTT_OUT, OUTPUT);
  pinMode(QSO_IN, INPUT);
  pinMode(FAN_OUT, OUTPUT);
  pinMode(IRQ_BEACON, INPUT); // FIXME: are pull ups needed in here?

  Serial.begin(9600);
  Serial.println("Repeater Starting");
  ptt.release();
  fan.off();
  
  myBeacon = new Beacon();
  myBeacon->init();
  delay(2000); // Give some time to complete the initialization (Needed!)

  //attachInterrupt(digitalPinToInterrupt(IRQ_BEACON), beacon_ISR, RISING);
  
  beaconController = new BeaconController(BEACON_TIME,myBeacon);

  OCR0A = 0xAF;  // Magic timer setup and IQR setup
  TIMSK0 |= _BV(OCIE0A); // Magic timer setup and IQR setup (II)

}

void beacon_ISR () { // Consider making this an abstract class interruptable, and have Beacon inheriting from it!
  //myBeacon->setState(BEACON_SENT);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) // variable being changed from an interrupt context, so, be atomic
 {
    beaconController->_state = BEACON_IDLE_ST; // FIXME, this interrupt seems to be triggered ?!?!
    beaconController->arm();
    Serial.println("INTERRUPT!!");
 }
}

bool finalInit = false;

void loop() {

/*
  busyBeacon = digitalRead(IRQ_BEACON);

  if(busyBeacon == false) 
  {
    beaconController->_state = BEACON_TX_ST;
  }
  else 
  {
    beaconController->_state = BEACON_IDLE_ST;
  } */

  if (finalInit == false) { // For initialization outside the void setup function
      beaconController->arm();
      finalInit = true;    
  }
  
  // Run the control state machines (and do not do much more here!)
  pttControl.runSTM();
  beaconController->runSTM();

  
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
