# The Hermes repeater controller [![Build](https://github.com/jaesparza/Hermes-repeater-controller/actions/workflows/build.yml/badge.svg)](https://github.com/jaesparza/Hermes-repeater-controller/actions/workflows/build.yml)
## Synopsis
The Hermes repeater controller delivers the basic functionality to manage a duplex repeater. In a nutshell, Hermes will:
* Control the PTT in the TX radio
* Activate/deactivate the repeater fan
* Limit the TX time to keep greedy users under control
* Launch periodically a short or a long beacon

## Configuration
All settings are in `src/Repeater.h`. Defaults:
* PTT is active low (pin 13).
* FAN is active high (pin 12).
* COR input is active low (pin 11), with the internal pull-up enabled and a 30 ms debounce.
* TX time-out: 3 minutes. PTT hang time: 2 seconds. Fan run-on: 5 seconds.
* Beacon every 10 minutes: short during a QSO, long otherwise, stopped if it runs past 2 minutes.
* State changes are logged on the serial port at 9600 baud. Set `HERMES_DEBUG` to `0` to turn this off.
* A 2-second watchdog resets the controller if it stops responding.

Additional details will be added in the future.

## Tests
Hermes has been tested in an Atmega168 8-bit microcontroller, mounted in an Arduino Duemilanove. Testing has been conducted in an ad-hoc test jig.

GitHub Actions builds the firmware with PlatformIO on every push and pull request, for the ATmega168 (`diecimilaatmega168`) and the Arduino Uno (`uno`). No unit tests have been developed yet.

To build locally, install [PlatformIO](https://platformio.org/) and run `pio run` (or `pio run -e diecimilaatmega168` for one board).

## Contributors
The control software has been written by
José A. Esparza - [OZ/EA2ECV](https://www.qrz.com/db/ea2ecv)

Additional team members working in the repeater updates are Roberto EA2EIE, Fernando EA2DLM and Dani EA2BB.

## Licenses
The software is released under [Attribution CC BY](https://creativecommons.org/licenses/by/4.0/)
