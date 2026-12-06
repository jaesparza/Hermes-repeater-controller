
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

#include <avr/wdt.h>

// HAL classes
#include "PTT.h"
#include "QSOin.h"
#include "FAN.h"
#include "Beacon.h"

// Control classes with the control STate Machines (STM)
#include "PTTController.h"
#include "BeaconController.h"

// Pointers to the Hardware Abstraction Layer class instances
Beacon * myBeacon;
QSOin * inQSO;
PTT * ptt;
FAN * fan;

// Pointers to the controller class instances
PTTController * pttControl;
BeaconController * beaconController;

void setup() {
  // The watchdog stays enabled across a watchdog reset: turn it off first.
  MCUSR = 0;
  wdt_disable();

  setupIOs();

  Serial.begin(9600);
  LOG("Repeater Starting");

  // Instantiate HAL
  inQSO = new QSOin(QSO_IN, QSO_DEBOUNCE_TIME);
  ptt = new PTT(PTT_OUT, PTT_TIME);
  fan = new FAN(FAN_OUT, FAN_TIME);
  myBeacon = new Beacon();

  myBeacon->init();
  delay(INIT_DELAY); // Give some time to complete the initialization (Needed!)

  // Instantiate controllers
  pttControl = new PTTController(ptt, inQSO, fan, MAX_PTT_DOWN_TIME);
  beaconController = new BeaconController(BEACON_TIME, myBeacon, inQSO, pttControl);
  beaconController->init();

  setupTimer();

  // Reset the controller if loop() stops running for 2 seconds.
  wdt_enable(WDTO_2S);
  LOG("Init done");
}

void loop() {
  wdt_reset();

  // Run the control state machines (and do not do much more here!)
  pttControl->runSTM();
  beaconController->runSTM();
}

// ISR invoked every millisecond.
// Updates the notion of time of all the classes that implement AbstractTimer.
// Their triggered() methods run here, so they must stay short.
ISR(TIMER0_COMPA_vect)
{
  unsigned long now = millis();
  ptt->update(now);
  fan->update(now);
  pttControl->update(now);
  beaconController->update(now);
}

void setupIOs() {
  digitalWrite(PTT_OUT, HIGH); // PTT is active low: set HIGH before it becomes an output
  pinMode(PTT_OUT, OUTPUT);
  pinMode(QSO_IN, INPUT_PULLUP);
  pinMode(FAN_OUT, OUTPUT);
  pinMode(IRQ_BEACON, INPUT_PULLUP);
}

void setupTimer() {
  //OCRn =  [ (clock_speed / Prescaler_value) * Desired_time_in_Seconds ] - 1
  OCR0A = 0xAF;  // Magic timer setup and IQR setup
  TIMSK0 |= _BV(OCIE0A); // Magic timer setup and IQR setup (II)
}
