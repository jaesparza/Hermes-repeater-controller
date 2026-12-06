# The Hermes repeater controller [![Build](https://github.com/jaesparza/Hermes-repeater-controller/actions/workflows/build.yml/badge.svg)](https://github.com/jaesparza/Hermes-repeater-controller/actions/workflows/build.yml)

Hermes is a minimal controller for a duplex amateur radio repeater. It runs on an Arduino with an ATmega168 or ATmega328P, and fits comfortably in the smaller ATmega168.

Hermes:
- **Keys the transmitter** while the receiver's COR (carrier operated relay) is active, and holds it for a short hang time after the signal drops.
- **Runs the cooling fan** while transmitting and for a while afterwards.
- **Limits transmit time.** A user who talks past the time-out is cut off until they stop transmitting.
- **Plays a voice beacon** every 10 minutes from a DFPlayer Mini MP3 module: a short beacon during a QSO, a long one otherwise.

Developed for the repeater task force of Unión de Radioaficionados Españoles (URE), Zaragoza branch.

## Contents
- [Hardware](#hardware)
- [Building and flashing](#building-and-flashing)
- [Configuration](#configuration)
- [How it works](#how-it-works)
- [Serial log](#serial-log)
- [Project layout](#project-layout)
- [Unit tests](#unit-tests)
- [Testing and known issues](#testing-and-known-issues)
- [Contributors](#contributors)
- [License](#license)

## Hardware

- Arduino board with an ATmega168 or ATmega328P at 16 MHz. Tested on an Arduino Duemilanove (ATmega168).
- DFPlayer Mini MP3 module with a micro SD card, for the beacons.
- Interface circuits from the Arduino to the repeater's receiver (COR), transmitter (PTT) and fan.

### Wiring

| Arduino pin | Direction | Connects to | Active level |
|---|---|---|---|
| 13 | Output | Transmitter PTT | Low = transmit |
| 11 | Input | Receiver COR | Low = signal present (internal pull-up enabled) |
| 12 | Output | Fan driver | High = fan on |
| 9 | Output | DFPlayer RX (software serial TX) | – |
| 8 | Input | DFPlayer TX (software serial RX) | – |
| 2 | Input | DFPlayer BUSY | Low = playing (internal pull-up enabled) |

Connect the DFPlayer's audio output to the transmitter's audio input.

Pin 13 is also the Arduino's on-board LED. The bootloader flashes it after an external reset (reset button or USB serial connection), which may key the transmitter briefly. Power-on and watchdog resets skip the bootloader. See item #10 in [BACKLOG.md](BACKLOG.md).

### Beacon audio

The DFPlayer plays tracks by number:

| Track | Beacon |
|---|---|
| 1 | Long beacon, played when the repeater is idle |
| 3 | Short beacon, played during a QSO |

The DFPlayer numbers tracks in the order the files were copied to the SD card, not by file name. Format the card as FAT32 and copy the files one at a time, in track order. Naming them `0001.mp3`, `0002.mp3`, `0003.mp3` keeps the order clear. Track 2 is not used.

If the DFPlayer does not answer at startup (not connected, or no SD card), Hermes logs it and keeps working as a repeater, without beacons.

## Building and flashing

The firmware is built with [PlatformIO](https://platformio.org/). Install it (`pip install platformio`, or the PlatformIO extension for VS Code), then from the repository root:

```sh
pio run                                    # build for all boards
pio run -e diecimilaatmega168 -t upload    # build and flash an ATmega168 Duemilanove
pio run -e uno -t upload                   # build and flash an Arduino Uno
pio device monitor -b 9600                 # watch the serial log
pio test -e native                         # run the unit tests on the PC
```

The boards are defined in `platformio.ini`. GitHub Actions builds both and runs the unit tests on every push and pull request.

## Configuration

All settings are in [`src/Repeater.h`](src/Repeater.h). Change them there and rebuild.

| Setting | Default | Meaning |
|---|---|---|
| `MAX_PTT_DOWN_TIME` | 3 min | TX time-out for a user |
| `PTT_TIME` | 2 s | PTT hang time after the COR drops |
| `FAN_TIME` | 5 s | Fan run-on time after transmitting stops |
| `BEACON_TIME` | 10 min | Time between beacons |
| `BEACON_START_TIMEOUT` | 2 s | Longest wait for the DFPlayer to start playing |
| `BEACON_MAX_TIME` | 2 min | A beacon still playing after this is stopped. Must be longer than the long beacon. |
| `QSO_DEBOUNCE_TIME` | 30 ms | How long the COR input must be stable before it counts |
| `HERMES_DEBUG` | 1 | Serial logging of state changes. Set to 0 to turn off. |

Times are in milliseconds. Keep the `UL` suffix on them (`180000UL`): an `int` on AVR is only 16 bits, so larger values without it overflow.

The pin assignments are at the top of the same file. The beacon volume (20 of 30) and track numbers are in `src/Beacon.cpp` and `src/Beacon.h`.

## How it works

A timer interrupt runs every millisecond and advances the software timers (PTT hang time, fan run-on, TX time-out, beacon interval). The interrupt only sets flags. All the logic runs in `loop()`, in two state machines:

**PTT controller** (`PTTController`)

| Mode | What happens | Next |
|---|---|---|
| Idle | Transmitter off after the hang time, fan off after its run-on time | COR active → TX |
| TX | Transmitter and fan on, TX time-out running | COR drops → Idle; time-out → Holding |
| Holding | User timed out: transmitter released | COR drops → Idle |

**Beacon controller** (`BeaconController`). Every `BEACON_TIME` it keys the transmitter and plays the short beacon if a QSO is in progress, or the long one if not. It waits for the DFPlayer's BUSY pin to go low (playback started) and then high again (playback finished), then releases the transmitter. If playback does not start within `BEACON_START_TIMEOUT`, or runs past `BEACON_MAX_TIME`, it gives up and releases the transmitter.

The beacon keys the transmitter separately from the user's state. A beacon does not reset a user's time-out, and a user who has timed out stays cut off after the beacon.

A 2-second watchdog resets the controller if `loop()` stops running.

## Serial log

With `HERMES_DEBUG` on, Hermes logs each state change at 9600 baud, for example:

```
Repeater Starting
Init done
PTT: TX
PTT: idle
Beacon: long
Beacon: done
PTT: time-out, holding
```

## Project layout

```
src/
  RepeaterControl.ino   setup(), loop() and the 1 ms timer interrupt
  Repeater.h            pins, times and logging switch
  PTTController.*       PTT state machine and TX time-out
  BeaconController.*    beacon state machine
  PTT.*, FAN.*          outputs with hang time / run-on
  QSOin.*               debounced COR input
  Beacon.*              DFPlayer Mini driver wrapper
  AbstractTimer.*       one-shot software timer base class
  libraries/DFRobotPlayer/   bundled DFRobotDFPlayerMini library
test/
  test_*/               unit test suites
  fakes/                host stand-ins for Arduino.h, SoftwareSerial, util/atomic.h
  fake_*.cpp            fake Arduino core and DFPlayer, shared by all suites
platformio.ini          PlatformIO boards and the native test environment
BACKLOG.md              code review findings and open follow-ups
```

## Unit tests

The logic runs on the PC under PlatformIO's `native` environment with the [Unity](https://www.throwtheswitch.org/unity) test framework:

```sh
pio test -e native                          # all suites
pio test -e native -f test_ptt_controller   # one suite
```

The firmware classes are built unchanged against fakes of the hardware: `millis()`, the pins and the serial log are simulated in `test/fake_arduino.cpp`, and the DFPlayer library in `test/fake_dfplayer.cpp`. A test sets the COR and BUSY inputs, moves the clock on one millisecond at a time (running the timers' `update()` as the interrupt does, then the state machines as `loop()` does) and checks the PTT and fan pins. The controller tests use the real times from `src/Repeater.h`.

| Suite | Covers |
|---|---|
| `test_abstract_timer` | One-shot timer: firing, re-arming, stopping |
| `test_outputs` | PTT hang time and fan run-on |
| `test_qsoin` | COR debounce |
| `test_beacon` | DFPlayer wrapper: init, missing player, track numbers, BUSY pin |
| `test_ptt_controller` | Relaying, hang time, TX time-out and holding, beacon keying |
| `test_beacon_controller` | Beacon interval, short/long choice, start and length time-outs, missing player, beacons during a timed-out over |

Not covered: `RepeaterControl.ino` (setup, the interrupt and watchdog wiring), the real DFPlayer library and timing on the AVR itself. On the PC `unsigned long` is 64 bits, so the 49-day `millis()` rollover of the AVR is not exercised.

## Testing and known issues

Hermes was tested on an ATmega168 in an Arduino Duemilanove, in an ad hoc test jig. CI checks that the firmware compiles for both boards and that the unit tests pass.

The fixes from the code review in [BACKLOG.md](BACKLOG.md) have not yet been tested on the repeater hardware. The open checks are listed at the end of that file.

## Contributors

Control software by José A. Esparza – [OZ/EA2ECV](https://www.qrz.com/db/ea2ecv).

Also working on the repeater updates: Roberto EA2EIE, Fernando EA2DLM and Dani EA2BB.

## License

The software is released under [Creative Commons Attribution (CC BY 4.0)](https://creativecommons.org/licenses/by/4.0/).
