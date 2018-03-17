
/**
 * HERMES Repeater controller
 * Minimal repeater controller with the following features:
 *   - PTT control: Switch radio in TX mode if COR relay is activated.
 *   - FAN control: Swithc FAN on for a period of time once radio is activated in TX:
 *   - Dual Beacon control: Launches either short or long beacon depending if QSO is on-going or not.
 * 
 * Developed in Cpp for the Arduino platform. 
 * Fits and works well in the smallest 8-bit MCU of the family (Atmega168) clocked at 16 MHz.
 * 
 * Author:  José A. E. Isasa - jaesparza@gmail.com
 *          OZ/EA2ECV
 *          
 * Developed for the repeater task force of Union de Radioaficionados Españoles URE - Zaragoza branch
 *
 * */

// Repeater configuration file
#include "Repeater.h"

// HAL classes
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"
#include "Beacon.h"

// Control classes with the control STate Machines (STM)
#include "PTTController.h"
#include "BeaconController.h"

volatile unsigned long currentMillis;

// Pointers to the Hardware Abstraction Layer class instances
Beacon * myBeacon;
QSOin * inQSO;
PTT * ptt;
FAN * fan;

// Pointers to the controller class instances
PTTController * pttControl;
BeaconController * beaconController;

// Global to indicate the state of the initialization between setup and loop contexts
bool finalInit = !POST_SETUP_COMPLETE;

void setup() {
    
  setupIOs();
  
  Serial.begin(9600);
  Serial.println("Repeater Starting");
    
  // Instantiate HAL
  inQSO = new QSOin(QSO_IN);
  ptt= new PTT(PTT_OUT,PTT_TIME);
  fan = new FAN(FAN_OUT, FAN_TIME);
  myBeacon = new Beacon();

  myBeacon->init();
  delay(INIT_DELAY); // Give some time to complete the initialization (Needed!)

  // Instantiate controllers
  pttControl = new PTTController(ptt,inQSO,fan,MAX_PTT_DOWN_TIME);
  beaconController = new BeaconController((unsigned long)BEACON_TIME,myBeacon,inQSO,pttControl);
 
  setupTimer();
}

void loop() {

  if (finalInit != POST_SETUP_COMPLETE) { // For initialization outside the void setup function
      //beaconController->arm();
      beaconController->init();
      Serial.println("Final init done");
      finalInit = POST_SETUP_COMPLETE;    
  } // Will run only once
  
  // Run the control state machines (and do not do much more here!)
  pttControl->runSTM();
  beaconController->runSTM();

  // Long functions will affect real-time performnace.
  // Since the real-time constraints in this application are soft this is not an issue.
}

// ISR invoked every millisencond
// Updated notion of time provided to all the classes that implement abstract timer.
SIGNAL(TIMER0_COMPA_vect) 
{
  currentMillis = millis();
  ptt->update(currentMillis);
  fan->update(currentMillis);
  pttControl->update(currentMillis);
  beaconController->update(currentMillis);
} 

void setupIOs() {
  pinMode(PTT_OUT, OUTPUT);
  pinMode(QSO_IN, INPUT);
  pinMode(FAN_OUT, OUTPUT);
  pinMode(IRQ_BEACON, INPUT_PULLUP);
}

void setupTimer() {
  //OCRn =  [ (clock_speed / Prescaler_value) * Desired_time_in_Seconds ] - 1
  OCR0A = 0xAF;  // Magic timer setup and IQR setup
  TIMSK0 |= _BV(OCIE0A); // Magic timer setup and IQR setup (II)
}
