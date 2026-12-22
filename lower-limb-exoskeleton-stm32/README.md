# Lower-Limb Exoskeleton (STM32)

A wearable frame that helps a person stand up. Thigh-muscle signals (EMG) show the intention, two IMUs measure the joints, and four worm-gear motors assist at hips and knees.

![Exoskeleton prototype with hip and knee joints, wiring and straps, held above a table](images/prototype.jpg)

*Photo of the original prototype.*

**[Project page](https://a-khan2002.github.io/projects/lower-limb-exoskeleton-stm32/)** · Part of the [embedded projects collection](../README.md)

> **Status:** The project notes report that the firmware compiles and its logic tests pass. It has **not yet been run on the finished hardware**, so check each output step by step.

## Contents

- [Overview](#overview)
- [Features](#features)
- [How it works](#how-it-works)
- [Hardware](#hardware)
- [Software and architecture](#software-and-architecture)
- [Installation, setup and running](#installation-setup-and-running)
- [Drawings and images](#drawings-and-images)
- [Tests](#tests)
- [Applications](#applications)
- [Limitations](#limitations)
- [Future improvements and variants](#future-improvements-and-variants)
- [Safety](#safety)
- [Paper and team](#paper-and-team)
- [License](#license)

## Overview

The frame supports the hips and knees while a person stands up. Thigh-muscle signals (EMG) show when the wearer wants to move, two IMUs measure the leg angles, and four worm-gear motors add force in proportion to muscle activity. It is a research prototype and not a medical device.

## Features

- Four-phase sit-to-stand sequence with PID control at 100 Hz
- Assistance is proportional to muscle activity
- EMG calibration for every wearer at start-up
- Motors stop on emergency stop, sensor loss or excessive speed; worm gears hold the pose
- Hold the blue button to sit down slowly

## How it works

1. At start-up the controller measures the IMU offsets, the relaxed muscle signal and the maximum effort of the wearer.
2. At 100 Hz, a complementary filter combines gyroscope and accelerometer data into thigh and shank angles.
3. Sit-to-stand has four phases: seated (hip 93°, knee 90°), lift-off (60°, 60°), mid-stance (30°, 30°) and standing (0°, 0°).
4. A new phase starts only while the wearer keeps pushing and both joints have arrived within 6°.
5. PID controllers move the joints. Motor power is limited to 35% duty multiplied by muscle activity.
6. Emergency stop, a lost IMU or a joint faster than 120°/s switches the motors off until the power is cycled. The worm gears hold the pose.

## Hardware

| Part | Qty |
|---|---|
| NUCLEO-F103RB (STM32F103RB) | 1 |
| EMG sensor module, 3.3 V envelope output, with electrodes | 2 |
| LSM9DS1 IMU module | 2 |
| IBT-2 (BTS7960) motor driver | 4 |
| 12 V high-torque worm-gear DC motor | 4 |
| 12 V battery with 20 A fuse | 1 |
| 5 V power bank for the controller | 1 |
| Emergency stop button with 2 normally-closed contacts | 1 |
| Aluminium frame, joint brackets, straps, mechanical end stops | 1 |

### Signal connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| EMG sensor: quadriceps | OUT | A0 PA0 | `PIN_EMG_QUAD` |
| EMG sensor: hamstring | OUT | A1 PA1 | `PIN_EMG_HAM` |
| Emergency stop | NC 1 | A2 PA4 | `PIN_ESTOP` |
| Right knee | RPWM | A3 PB0 | `PIN_RKNEE_R` |
| Right knee | LPWM | CN10-24 PB1 | `PIN_RKNEE_L` |
| Right hip: LPWM wire | LPWM | CN10-14 PA11 | `PIN_RHIP_L` |
| Left knee | RPWM | D12 PA6 | `PIN_LKNEE_R` |
| Left knee | LPWM | D11 PA7 | `PIN_LKNEE_L` |
| Left hip | RPWM | D7 PA8 | `PIN_LHIP_R` |
| Left hip | LPWM | D8 PA9 | `PIN_LHIP_L` |
| EN bus | all R_EN, L_EN | D4 PB5 | `PIN_ENABLE` |
| Right hip | RPWM | D2 PA10 | `PIN_RHIP_R` |

All connections, including power and ground: [pinout.csv](hardware/pinout.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/lower-limb-exoskeleton-stm32-architecture.svg)

The firmware is Arduino C++ for the STM32 NUCLEO-F103RB. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `exoskeleton.ino` | Sensors, calibration, fault handling, 100 Hz loop |
| `config.h` | Pins, duty limits, thresholds, PID values |
| `exo_control.h` | Filter, muscle activity, phases and PID |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Add the STM32 boards package (`https://github.com/stm32duino/BoardManagerFiles/raw/main/package_stmicroelectronics_index.json`), choose **Nucleo-64 > Nucleo F103RB**.
3. Read [docs/SAFETY.md](docs/SAFETY.md) and finish the bench tests with an empty frame.
4. Upload `firmware/exoskeleton` and open the Serial Monitor at 115200.
5. Sit still for the zero calibration, then tighten the thigh when asked.

## Drawings and images

### The four sit-to-stand phases and their target angles

![Drawing of four sit-to-stand phases with hip and knee angles](docs/sit-to-stand-phases.png)

### Wiring diagram

![Wiring diagram of the NUCLEO board, EMG sensors, IMUs and four motor drivers](docs/wiring.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Research and teaching in assistive robotics
- Studying EMG-based intention detection
- Practising safe motor control and fault handling

## Limitations

- Research prototype. Not a medical device, and not to be used for treatment.
- The PID values must be tuned on a bench with an empty frame.
- The torso is assumed to be vertical, so leaning forward changes the calculated hip angle.
- Only standing up and slow sitting are covered. There is no walking mode.
- The results in the paper belong to the original prototype and its own firmware, not to this code.

## Future improvements and variants

- **Servo joints:** High-torque servos (about 200 kg·cm) remove the external drivers
- **Walking mode:** Add foot-pressure sensors to detect stance and swing
- **Data logging:** Send the CSV output to the Raspberry Pi dashboard

## Safety

- Research prototype. Not a medical device.

## Paper and team

The prototype is described in *Design and Mathematical Analysis of a DC Gear Motor-Driven Lower Limb Assistive Robotic Exoskeleton* (Abdullah Khan, Haider Ali). Final-year project team: Muhammad Aamir, Abdullah Khan and Mubashar Aslam, COMSATS University Islamabad, Attock Campus. Supervisor: Engr. Qazi Zia Ullah. Co-supervisors: Dr. Yasir Muhammad and Dr. Muhammad Aurangzeb.

The firmware here is a new reference implementation written from the method in the paper (phases, complementary filter, PID, proportional assistance). The measured results in the paper belong to the original prototype and its own firmware, not to this code.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
