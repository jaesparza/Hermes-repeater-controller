#ifndef REPEATER_H
#define REPEATER_H

#include "Arduino.h"

// Pins
// PTT is active low. Pin 13 is also the on-board LED, which the bootloader
// flashes after an external reset (reset button or USB serial connection).
#define PTT_OUT     13
#define QSO_IN      11  // COR input, active low, internal pull-up enabled
#define FAN_OUT     12  // Active high
#define SOFT_TX      9  // To the DFPlayer RX
#define SOFT_RX      8  // From the DFPlayer TX
#define IRQ_BEACON   2  // DFPlayer BUSY output, low while playing

// Times in milliseconds. Keep the UL suffix: an int on AVR is only 16 bits.
#define PTT_TIME              2000UL    // PTT hang time after the COR drops
#define FAN_TIME              5000UL    // Fan run-on time after TX ends
#define BEACON_TIME           600000UL  // Time between beacons (10 minutes)
#define MAX_PTT_DOWN_TIME     180000UL  // TX time-out for a user (3 minutes)
#define BEACON_START_TIMEOUT  2000UL    // Max wait for the DFPlayer to start playing
#define BEACON_MAX_TIME       120000UL  // Max beacon length before it is stopped
#define QSO_DEBOUNCE_TIME     30UL      // COR input must be stable this long

// Initialization delay configuration
#define INIT_DELAY            2000

// Serial logging of state changes (9600 baud). Set to 0 to disable.
#ifndef HERMES_DEBUG
#define HERMES_DEBUG 1
#endif

#if HERMES_DEBUG
#define LOG(msg) Serial.println(F(msg))
#else
#define LOG(msg) do {} while (0)
#endif

#endif // REPEATER_H
