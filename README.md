# SG90 9g Servo Control — TDD Project (Windows + Arduino IDE, Mega 2560 R3)

## Layout
```
ServoTDD/                          <- this is the Arduino library
  library.properties
  src/
    IServoDriver.h                 <- hardware abstraction interface
    ServoController.h / .cpp       <- testable logic, NO Arduino dependency
    ArduinoServoDriver.h           <- real Servo.h adapter (embedded only)
  examples/
    ServoSweep/ServoSweep.ino      <- the sketch you open in Arduino IDE

test_native/                       <- run unit tests on your Windows PC
  MockServoDriver.h
  test_runner.cpp
  run_tests.bat                    <- double-click to build + run tests
```

## 1. Install Arduino IDE
Download from https://www.arduino.cc/en/software (Windows installer), install,
plug in the Mega 2560. Windows should install the driver automatically; if the
board doesn't appear under **Tools > Port**, install the CH340 driver
(search "CH340 driver Windows" — only needed on clone boards using that chip).

## 2. Install the library
Arduino IDE looks for libraries in `Documents\Arduino\libraries\`. Copy the
entire `ServoTDD` folder there:
```
Documents\Arduino\libraries\ServoTDD\
```
Restart Arduino IDE if it was open.

## 3. Install the Servo dependency
**Tools > Manage Libraries...** → search "Servo" → install the one by
Arduino (Michael Margolis). It's usually bundled already.

## 4. Open and flash the sketch
**File > Examples > ServoTDD > ServoSweep** (it'll show up under "Examples
from Custom Libraries"). Then:
- **Tools > Board > Arduino Mega or Mega 2560**
- **Tools > Port** → select your board's COM port
- Click **Upload** (→ arrow icon)

## 5. Wiring
- Servo signal wire → pin **D9**
- Servo **+** → external 5V supply (**not** the Mega's 5V/USB rail — that's
  the usual cause of "servo buzzes but doesn't rotate")
- Servo **GND** → shared ground with the Mega's GND

## 6. Test it
**Tools > Serial Monitor**, set baud to **115200**, type an angle (0–180) and
press Enter. The servo moves and the monitor echoes the angle back.

---

## Run unit tests on Windows (the actual TDD loop)

Arduino IDE itself can't run host-side unit tests, but `ServoController` has
zero Arduino dependency, so any plain Windows C++ compiler can test it
directly — no PlatformIO, no Linux, no MCU needed.

**One-time setup — install a compiler:**
1. Download [w64devkit](https://github.com/skeeto/w64devkit/releases) (just a
   zip, no installer) — or use MinGW-w64 from [MSYS2](https://www.msys2.org/)
   if you already have it.
2. Unzip w64devkit, run `w64devkit.exe` — this opens a terminal with `g++`
   already on PATH.

**Run the tests:**
```
cd test_native
g++ -std=gnu++17 -I../ServoTDD/src test_runner.cpp ../ServoTDD/src/ServoController.cpp -o test_runner.exe
test_runner.exe
```
Or just double-click `run_tests.bat` (after the one-time compiler setup —
it needs `g++` reachable, so run it from inside the w64devkit terminal, or
add w64devkit's `bin` folder to your Windows PATH first).

Expected output: `13/13 checks passed — ALL TESTS PASSED`.

**The actual TDD workflow:**
1. Edit `test_native/test_runner.cpp` — add a new `test_xxx()` function for
   the behavior you want, call it from `main()`. Run it — it should fail.
2. Implement the change in `ServoTDD/src/ServoController.cpp`.
3. Re-run `run_tests.bat` until it passes.
4. Once logic is solid, copy `ServoController.cpp`/`.h` are already shared
   with the library — just re-upload `ServoSweep.ino` from Arduino IDE to
   test on real hardware.

## Coding standards
- Classes `PascalCase`, methods/variables `camelCase`, members end in `_`.
- All servo logic/validation lives in `ServoController` (testable). Only the
  unavoidable Arduino calls live in `ArduinoServoDriver` (not unit tested,
  kept deliberately tiny).
- Every public method on `ServoController` should have a test in
  `test_runner.cpp` before being considered done.
- Optional: install the **clang-format** extension in VS Code or Arduino IDE
  2.x for consistent formatting (Google base style, 4-space indent).
