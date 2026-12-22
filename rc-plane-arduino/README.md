# RC Plane with Arduino Radio

A home-made radio-controlled plane: Arduino Nano transmitter, Arduino Nano receiver and three airframe designs with dimensions.

![Cardboard model jet with a red, white and green nose on a table](images/assembled-plane.jpg)

*Photo of an assembled model. The three plans here are separate designs, not a copy of it.*

**[Project page](https://a-khan2002.github.io/projects/rc-plane-arduino/)** · Part of the [embedded projects collection](../README.md)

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
- [License](#license)

## Overview

Instead of a bought radio, two Arduino Nanos with nRF24L01+ modules control the plane. The receiver drives one motor and up to three servos. The project includes plans for a slot-propeller jet, a trainer and a flying wing.

## Features

- 4 channels plus arm and auxiliary switches over nRF24L01+
- Elevon mixing for jets and flying wings, normal mode for a trainer
- Motor off within 0.5 s when the radio link is lost
- The arm switch must be seen OFF once after power-up

## How it works

1. The transmitter reads two joysticks, an arm switch and an auxiliary switch and sends them by radio at 250 kbit/s.
2. The receiver mixes pitch and roll for two elevons. For the trainer, one setting changes this to separate aileron and elevator.
3. Direction, trim and travel of each surface are set in `config.h`.
4. The motor runs only while the arm switch is on. The switch must be seen off once after power-up.
5. If no packet arrives for 0.5 s, the motor stops and the surfaces return to neutral.

## Hardware

| Part | Qty |
|---|---|
| Arduino Nano | 2 |
| nRF24L01+ PA/LNA with antenna | 2 |
| AMS1117-3.3 adapter module, 10 µF capacitor | 2 |
| Two-axis joystick module | 2 |
| Toggle switch | 2 |
| A2212 brushless motor (KV: see the design you choose) | 1 |
| ESC 30-40 A with 5 V BEC | 1 |
| Propeller (size: see the design you choose) | 2 |
| 9 g servo SG90 / MG90S | 2 |
| 3S LiPo 1300-2200 mAh and balance charger | 1 |
| 2S Li-ion battery for the transmitter | 1 |
| 5 mm foam board, hot glue, tape, 3 mm carbon or bamboo rod | 1 |

### Receiver connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| nRF24L01+ PA/LNA | CE | D9 | `PIN_CE` |
| nRF24L01+ PA/LNA | CSN | D10 | `PIN_CSN` |
| Rudder servo (optional) | signal | D7 | `PIN_RUDDER` |
| Right elevon servo | signal | D6 | `PIN_RIGHT` |
| Left elevon servo | signal | D5 | `PIN_LEFT` |
| ESC 30-40 A | signal | D3 | `PIN_ESC` |

### Transmitter connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| Left joystick | VRy | A0 | `PIN_THROTTLE` |
| Left joystick | VRx | A1 | `PIN_YAW` |
| Right joystick | VRy | A2 | `PIN_PITCH` |
| Right joystick | VRx | A3 | `PIN_ROLL` |
| nRF24L01+ PA/LNA | CE | D9 | `PIN_CE` |
| nRF24L01+ PA/LNA | CSN | D10 | `PIN_CSN` |
| Status LED | + (220 ohm) | D4 | `PIN_LED` |
| ARM switch | 1 | D2 | `PIN_ARM` |
| AUX switch | 1 | D3 | `PIN_AUX` |

All connections, including power and ground: [pinout-receiver.csv](hardware/pinout-receiver.csv), [pinout-transmitter.csv](hardware/pinout-transmitter.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/rc-plane-arduino-architecture.svg)

The firmware is Arduino C++ for the Arduino Nano. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `transmitter/` | Joysticks, switches and radio |
| `receiver_plane/` | Radio, fail-safe, motor and servos |
| `mixer.h` | Elevon mixing and servo pulse calculation |
| `packet.h` | Radio data shared by both sides |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Tools > Manage Libraries** install: `RF24`, `Servo`.
3. Select **Arduino Nano**. If the upload fails, choose **ATmega328P (Old Bootloader)**.
4. Upload `firmware/transmitter` to the hand-held Nano and `firmware/receiver_plane` to the plane.
5. With the **propeller removed**, check: stick back = both elevons up; stick right = right elevon up, left down. Use the `REVERSE_` settings in `config.h` to correct a direction.
6. Set the balance point shown in the drawing by moving the battery.
7. Range test: walk 50 m away with the motor off. All controls must still respond.
8. First flight: no wind, large open field, a gentle hand launch with a helper.

## Drawings and images

### Photo of cut parts

![Cardboard and paper parts of a model plane laid out on a floor](images/cut-parts.jpg)

### Design A: slot-propeller jet

![Dimensioned plan of the slot-propeller jet](docs/plane-a-jet.png)

### Design B: trainer, the one to fly first

![Dimensioned plan of the trainer plane](docs/plane-b-trainer.png)

### Design C: flying wing

![Dimensioned plan of the flying wing](docs/plane-c-flying-wing.png)

### Transmitter wiring

![Transmitter wiring with two joysticks and radio module](docs/wiring-transmitter.png)

### Receiver wiring

![Receiver wiring with ESC, servos and radio module](docs/wiring-receiver.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Learning radio control and fail-safe design
- Building foam aircraft on a small budget
- Teaching control surfaces and mixing

## Limitations

- The three designs are calculated starting points and have not been test-flown.
- There is no stabilisation, so the pilot corrects everything.
- The real radio range is not measured. Do the range test in the build steps before flying.

## Future improvements and variants

- **Bought radio:** Use a FlySky set and connect servos and ESC directly to its receiver
- **Telemetry:** Send battery voltage back with nRF24 acknowledgement payloads
- **Stabilised:** Add an MPU6050 and use the PID code from the quadcopter project

## Safety

- Fly only where local rules allow it, away from people, roads and airports.
- Never charge a LiPo unattended. Do not use swollen packs.
- The drawings are calculated starting points, not a copy of the model in the photo. They have not been test-flown.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses. RF24 is GPL: if you distribute a compiled firmware file that contains it, GPL terms apply to that file.
