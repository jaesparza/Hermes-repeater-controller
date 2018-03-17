#ifndef REPEATER_H
#define REPEATER_H

// Configure the pins as used
#define PTT_OUT                 13
#define QSO_IN                  11
#define FAN_OUT                 12
#define SOFT_TX     9
#define SOFT_RX     8
#define IRQ_BEACON  2

// Timeouts defined in milliseconds
#define PTT_TIME              2000
#define FAN_TIME              5000
#define BEACON_TIME           600000
#define MAX_PTT_DOWN_TIME     6000

// Initialization delay configuration
#define INIT_DELAY            2000
#define POST_SETUP_COMPLETE      1

#endif // REPEATER_H
