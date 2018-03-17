# The Hermes repeater controller ![Build Status](https://api.travis-ci.org/jaesparza/Hermes-repeater-controller.svg?branch=master)](https://travis-ci.org/jaesparza/Hermes-repeater-controller)
## Synopsis
The Hermes repeater controller delivers the basic functionality to manage a duplex repeater. In a nutshell, Hermes will:
* Control the PTT in the TX radio
* Activate/deactivate the repeater fan
* Limit the TX time to keep greedy users under control
* Launch periodically a short or a long beacon

## Configuration
Default settings:
* PTT is active low.
* FAN is active high.
* Time settings are defined in Repeater.h

Additional details will be added in the future.

## Tests
Hermes has been tested in an Atmega168 8-bit microcontroller, mounted in an Arduino Duemilanove. Testing has been conducted in an ad-hoc test jig.

At this point only a build test runs in travis. No unit tests have been developed yet.

## Contributors
The control software has been written by
José A. Esparza - [OZ/EA2ECV](https://www.qrz.com/db/ea2ecv)

Additional team members working in the repeater updates are Roberto EA2EIE, Fernando EA2DLM and Dani EA2BB.

## Licenses
The software is released under [Attribution CC BY](https://creativecommons.org/licenses/by/4.0/)
