# Backlog

Findings from a code review of the firmware at commit `2fbeb3e` (the baseline), in priority order.

All findings have a code fix. Everything below still needs checking on the real repeater hardware before it goes into service: see [Open follow-ups](#open-follow-ups).

| Priority | Meaning |
|---|---|
| **P0** | Can take the repeater off the air or leave the transmitter keyed. Fix first. |
| **P1** | Wrong behaviour in normal operation, or a single fault takes the repeater down. |
| **P2** | Wrong behaviour in edge cases, or a missing safety net. |
| **P3** | Minor issues, robustness and code hygiene. |

| # | Priority | Title | Status |
|---|---|---|---|
| 1 | P0 | [Beacon start runs inside the timer interrupt and can freeze the controller](#1-p0--beacon-start-runs-inside-the-timer-interrupt-and-can-freeze-the-controller) | Fixed |
| 2 | P1 | [TX time limit is 6 seconds and cannot be set above 32.7 seconds](#2-p1--tx-time-limit-is-6-seconds-and-cannot-be-set-above-327-seconds) | Fixed – confirm value |
| 3 | P1 | [A DFPlayer or SD card fault at boot stops the whole repeater](#3-p1--a-dfplayer-or-sd-card-fault-at-boot-stops-the-whole-repeater) | Fixed |
| 4 | P1 | [Timer state is uninitialised, so timers misfire after power-on or reset](#4-p1--timer-state-is-uninitialised-so-timers-misfire-after-power-on-or-reset) | Fixed |
| 5 | P1 | [No TX time limit while a beacon plays](#5-p1--no-tx-time-limit-while-a-beacon-plays) | Fixed – confirm value |
| 6 | P2 | [Beacons reset or bypass the TX time limit](#6-p2--beacons-reset-or-bypass-the-tx-time-limit) | Fixed |
| 7 | P2 | [Beacon end detection can cut a beacon short](#7-p2--beacon-end-detection-can-cut-a-beacon-short) | Fixed – verify on hardware |
| 8 | P2 | [No watchdog](#8-p2--no-watchdog) | Fixed |
| 9 | P2 | [Debug logging on every loop slows the controller and wastes RAM](#9-p2--debug-logging-on-every-loop-slows-the-controller-and-wastes-ram) | Fixed |
| 10 | P3 | [PTT can key briefly during reset and boot](#10-p3--ptt-can-key-briefly-during-reset-and-boot) | Partly fixed – hardware |
| 11 | P3 | [COR input has no pull-up and no debounce](#11-p3--cor-input-has-no-pull-up-and-no-debounce) | Fixed – verify on hardware |
| 12 | P3 | [Code hygiene](#12-p3--code-hygiene) | Fixed |

---

## 1. P0 – Beacon start runs inside the timer interrupt and can freeze the controller

**Where:** `src/RepeaterControl.ino:89` (ISR), `src/BeaconController.cpp:5-26` (`triggered()`), `src/libraries/DFRobotPlayer/DFRobotDFPlayerMini.cpp:33-40` and `:267`

**Problem:** `BeaconController::triggered()` is called from `AbstractTimer::update()`, which runs inside the `TIMER0_COMPA` interrupt. It calls `playShort()` / `playLong()`, which sends a command to the DFPlayer over SoftwareSerial. The DFPlayer library has ACK enabled (the default), so before sending it waits in `while (_isSending) { available(); }` for the ACK of the previous command.

Inside an interrupt, all other interrupts are disabled:
- SoftwareSerial cannot receive, because its pin-change interrupt cannot run. The wait only ends if the ACK is already in the receive buffer.
- `millis()` does not advance, because the Timer0 overflow interrupt cannot run. The library's 500 ms timeout therefore never fires.

**Impact:** If the previous ACK is missing (DFPlayer reset, brown-out, loose wire, noise), the controller locks up inside the interrupt forever. If a user is transmitting at that moment, the PTT stays keyed until someone power-cycles the site. Even when it works, the ISR spends about 10 ms sending bytes and also calls `Serial.println`, so `millis()` loses time.

**Fix:** In `triggered()`, only set a flag (for example `_state = BEACON_START_ST`). Do the QSO check, `externalPTTrequest()` and `playShort()` / `playLong()` in `BeaconController::runSTM()`, which runs in `loop()`. Remove all `Serial` calls from interrupt context. Also see #8.

**Done:** `BeaconController::triggered()` now only sets `BEACON_START_ST`. `runSTM()`, in `loop()`, checks the QSO, keys the PTT and starts playback. No interrupt handler does serial or DFPlayer I/O any more.

## 2. P1 – TX time limit is 6 seconds and cannot be set above 32.7 seconds

**Where:** `src/Repeater.h:16`, `src/PTTController.h:21`, `src/PTT.h:15`, `src/FAN.h:19`

**Problem:** `MAX_PTT_DOWN_TIME` is `6000` ms. The timer starts when a user keys up, so any over longer than 6 seconds is cut off (state `MODE_HOLDING`). This looks like a value left over from bench testing; repeater time-out timers are usually a few minutes.

The value cannot simply be raised. `PTTController(..., int timeMax)` takes an `int`, which is 16 bits on AVR. Anything above 32767 ms wraps, so `180000` (3 minutes) becomes `-16608`, which is then stored as a huge `unsigned long`. `PTT(int pin, int releaseDelay)` has the same limit, and `FAN::_extraTime` is an `int` too (currently unused).

**Fix:** Change these parameters and members to `unsigned long`, write the constants with a `UL` suffix (`180000UL`), and set `MAX_PTT_DOWN_TIME` to the intended value. Confirm the intended value with the repeater team.

**Done:** Times are `unsigned long` throughout and the constants use `UL`. `MAX_PTT_DOWN_TIME` is now `180000UL` (3 minutes). **Confirm this value with the repeater team.**

## 3. P1 – A DFPlayer or SD card fault at boot stops the whole repeater

**Where:** `src/Beacon.cpp:15-21`

**Problem:** If `_dfPlayer->begin()` fails (DFPlayer not answering, no SD card), `Beacon::init()` enters `while(true);`. The code comment already flags this.

**Impact:** A fault in an optional feature (beacon audio) takes down the core repeater: there is no PTT, fan or time-out control until the fault is fixed and the controller is restarted.

**Fix:** Record the failure (for example a `_ready` flag), log it, and continue. `playShort()` / `playLong()` do nothing when the player is not ready, and `BeaconController` skips the beacon cycle. Optionally retry `begin()` later.

**Done:** `Beacon::init()` logs the failure and returns `false`. The repeater keeps running and `BeaconController` skips beacons while the player is not ready. There is no automatic retry, because `begin()` blocks for up to 3.5 s.

## 4. P1 – Timer state is uninitialised, so timers misfire after power-on or reset

**Where:** `src/AbstractTimer.h:14-17`, `src/AbstractTimer.cpp:28-33`

**Problem:** `AbstractTimer` has no constructor, and the subclasses never set `_active` or `previousMillis`. The objects are created with `new` on the heap, which is not zeroed, so both start with whatever is in RAM: random after power-on, the old values after a reset.

`arm()` only resets `previousMillis` when `_active == 0`. If `_active` starts non-zero, `BeaconController::init()` keeps the garbage `previousMillis`, and `nowMillis - previousMillis` is usually huge. The first beacon then fires immediately after boot, or at a random time, instead of after `BEACON_TIME`. The ISR also starts calling `update()` on all four timers before `loop()` has run, so a garbage `_active == 1` can trigger a timer early, for example putting `PTTController` into `MODE_HOLDING`.

**Fix:** Add an `AbstractTimer` constructor that sets `_active = 0` and `previousMillis = 0`. Make `_active` and `previousMillis` `volatile` (`_active` is shared with the ISR).

**Done:** `AbstractTimer` has a constructor that clears its state. `_active` and `_previousMillis` are `volatile`, and `arm()` is atomic. `arm()` now records `millis()` directly instead of using `0` as a "not started" marker.

## 5. P1 – No TX time limit while a beacon plays

**Where:** `src/PTTController.cpp:46-50`, `src/BeaconController.cpp:45-63`

**Problem:** In `EXTERNAL_REQUESTED`, `PTTController` calls `stop()` on its time-out timer and keys the PTT until `BeaconController` calls `externalPTTrelease()`. That only happens when the DFPlayer BUSY pin (`IRQ_BEACON`) goes high.

**Impact:** If BUSY stays low (DFPlayer stuck, track looping, wiring fault), the transmitter stays keyed indefinitely.

**Fix:** Give the beacon a maximum duration: keep a time-out running in `EXTERNAL_REQUESTED`, or add one in `BEACON_TX_ST` that forces `BEACON_IDLE_ST`.

**Done:** New `BEACON_MAX_TIME` (`120000UL`, 2 minutes): if BUSY is still low after that, playback is stopped and the PTT released. **Confirm it is longer than the long beacon.**

## 6. P2 – Beacons reset or bypass the TX time limit

**Where:** `src/BeaconController.cpp:9-20`, `src/PTTController.cpp:13-15`, `:58-61`

**Problem:** When the beacon fires, `externalPTTrequest()` sets the state to `EXTERNAL_REQUESTED`, whatever the current state is. Afterwards `externalPTTrelease()` sets `MODE_IDLE`. If the COR is still active, the next loop goes to `MODE_TX`, which re-arms the time-out timer from zero.

**Impact:**
- A user held off in `MODE_HOLDING` is relayed again after the beacon, for another full time-out period.
- A user in `MODE_TX` gets their time-out restarted after each beacon.

**Fix:** Remember the state before the beacon and return to it, or keep the time-out timer running across the beacon and stay in `MODE_HOLDING` if it has already expired.

**Done:** The beacon keys the PTT through a separate flag (`_external`) and no longer changes `PTTController`'s mode or its time-out timer. A held user stays held, and a user's time-out keeps counting through a beacon.

## 7. P2 – Beacon end detection can cut a beacon short

**Where:** `src/BeaconController.cpp:47-63`

**Problem:** After starting playback, `runSTM()` waits a fixed `delay(100)` and then treats BUSY high as "beacon finished". If the DFPlayer takes longer than 100 ms to pull BUSY low (it varies with the SD card and file), the controller goes back to idle and releases the PTT after the 2 s hang time while the audio is still playing.

**Fix:** After starting playback, wait for BUSY to go low (with a timeout, for example 1 s) before watching for it to go high again. Verify on the real hardware.

**Done:** The fixed `delay(100)` is gone. After starting playback the controller waits up to `BEACON_START_TIMEOUT` (2 s) for BUSY to go low, then waits for it to go high again.

## 8. P2 – No watchdog

**Where:** `src/RepeaterControl.ino` (`setup()` / `loop()`)

**Problem:** Nothing recovers the controller from a hang (#1, #3, or any future bug). For unattended equipment that can leave a transmitter keyed, a watchdog is the usual safety net.

**Fix:** Enable the AVR watchdog (`wdt_enable(WDTO_2S)`) once setup is done and call `wdt_reset()` in `loop()`. Check that the ATmega168 bootloader handles watchdog resets; some old bootloaders reset in a loop.

**Done:** The watchdog is enabled with a 2 s timeout at the end of `setup()` and reset in `loop()`. The stock ATmega168 bootloader (`ATmegaBOOT_168`) clears the watchdog and starts the app straight away after a watchdog reset, so there is no reset loop.

## 9. P2 – Debug logging on every loop slows the controller and wastes RAM

**Where:** `src/PTTController.cpp:18-19`, `src/Beacon.cpp:37-40`, `src/BeaconController.cpp:7`, `:40-60`

**Problem:** `PTTController::runSTM()` prints about 17 characters on every pass of `loop()`; during a beacon, `Beacon::getState()` and `BeaconController::runSTM()` print more. At 9600 baud the serial buffer fills, so `loop()` is limited to roughly 50 passes per second, which slows COR response. The string literals are not wrapped in `F()`, so they take SRAM on a chip that has 1 KB. The PTT log also prints the label with `println` and then the value with `print`, so values land on the next label's line.

**Fix:** Log only on state changes, put the logging behind a `#define DEBUG`, and use `F("...")` for literals.

**Done:** Logging only on state changes, through `LOG("...")`, which stores strings in flash. Set `HERMES_DEBUG` to `0` in `Repeater.h` to turn it off. Static RAM use dropped from 524 to 367 bytes.

## 10. P3 – PTT can key briefly during reset and boot

**Where:** `src/Repeater.h:5`, `src/RepeaterControl.ino:99`

**Problem:** The PTT is active-low on pin 13.
- `setupIOs()` calls `pinMode(PTT_OUT, OUTPUT)` before anything writes HIGH, so the pin is driven LOW (PTT keyed) until the `PTT` constructor runs.
- Pin 13 is also the on-board LED, which the bootloader flashes at reset, so the PTT may key during every reset.

**Fix:** Call `digitalWrite(PTT_OUT, HIGH)` before `pinMode(PTT_OUT, OUTPUT)`. Consider moving PTT to a pin the bootloader doesn't touch, and check with a scope what the line does during reset.

**Done:** `setupIOs()` now writes HIGH before making the pin an output. Pin 13 is still the PTT; moving it is a hardware change. After a power-on or watchdog reset the bootloader skips straight to the app; only an external reset (reset button, USB serial) runs it and flashes pin 13.

## 11. P3 – COR input has no pull-up and no debounce

**Where:** `src/RepeaterControl.ino:100`, `src/QSOin.cpp:3-5`

**Problem:** `QSO_IN` is a plain `INPUT`, and `QSO_ACTIVE` is LOW. If the COR line is disconnected or the receiver is off, the pin floats and can key the repeater at random. There is no debounce, so a noisy COR toggles the state machine (the 2 s PTT hang time hides some of it).

**Fix:** Use `INPUT_PULLUP` if the COR circuit is open-collector or open-drain (check the hardware), and require the input to be stable for a few milliseconds before changing state.

**Done:** `QSO_IN` uses `INPUT_PULLUP` and is debounced (`QSO_DEBOUNCE_TIME`, 30 ms). **Check that the COR circuit works with the internal pull-up.**

## 12. P3 – Code hygiene

- `src/RepeaterControl.ino:89`: `SIGNAL()` is deprecated; use `ISR(TIMER0_COMPA_vect)`.
- `src/AbstractTimer.cpp:10`: the `ATOMIC_BLOCK` in `update()` adds nothing, because `update()` only runs inside the ISR. The atomicity that matters is in `arm()` / `stop()`, which run from `loop()` and touch the same fields.
- `src/PTTController.h:9-15`: `_state` mixes `MODE_*` values (0–3) with `EXTERNAL_REQUESTED` (5). `_externalRequested` and `EXTERNAL_RELEASED` are never used. Use one `enum` for the states.
- Unused members: `PTT::_releasing`, `FAN::_extraTime`, `Beacon::setState()` / `_sent`, `AbstractTimer::resetTimer()`.
- `AbstractTimer` has virtual methods but no virtual destructor. It is harmless today because nothing is deleted.

**Done:** All items done: `ISR()` instead of `SIGNAL()`, an `enum` for the PTT modes, unused members and the redundant `ATOMIC_BLOCK` removed, and a virtual destructor added.

---

## Open follow-ups

Checks to do on the real hardware before the new firmware goes into service:

- [ ] Confirm `MAX_PTT_DOWN_TIME` (3 minutes) and `BEACON_MAX_TIME` (2 minutes) with the repeater team (#2, #5).
- [ ] Check that the DFPlayer pulls BUSY low within `BEACON_START_TIMEOUT` (2 s) and that both beacons play to the end (#7).
- [ ] Check the COR input with the internal pull-up enabled, with the receiver both connected and disconnected (#11).
- [ ] Watch the PTT line on a scope during power-on and after pressing reset (#10). If the bootloader's pin 13 flash keys the transmitter, move PTT to another pin.
- [ ] Remove the SD card and check that the repeater still relays and logs "Beacons disabled" (#3).
- [ ] Hold the PTT open past the time-out with a beacon in the middle, and check the user is cut off at 3 minutes (#6).
