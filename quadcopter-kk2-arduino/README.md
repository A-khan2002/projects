# Quadcopter: KK2.0 and Arduino

One F450-size quadcopter, two ways to control it: a KK2.0 flight controller (recommended for flying) or a flight controller written from scratch on an Arduino Nano (for learning).

![Top-view drawing of a quad X frame with motor numbers and rotation directions](docs/frame-layout.png)

*Drawing of the frame, motor numbers and directions.*

**[Project page](https://a-khan2002.github.io/projects/quadcopter-kk2-arduino/)** · Part of the [embedded projects collection](../README.md)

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

The same F450-size frame can be controlled in two ways. Version A connects a KK2.0 board to an Arduino radio receiver and is the recommended choice for flying. Version B is a flight controller written from scratch on an Arduino Nano, made for learning how stabilisation works.

## Features

- **Version A:** KK2.0 with an Arduino radio receiver, or any bought receiver
- **Version B:** 250 Hz self-levelling controller with MPU6050 and cascaded PID
- Arms only with throttle down and the frame level
- Motors stop on lost radio, sensor failure or a flip over 70 degrees

## How it works

1. The hand-held Arduino Nano reads two joysticks and two switches and sends them by nRF24L01+ radio.
2. **Version A:** a second Nano converts the radio packets to five receiver channels for the KK2.0.
3. **Version B:** a second Nano reads the MPU6050 gyroscope and accelerometer 250 times per second.
4. A complementary filter calculates roll and pitch. An angle loop sets the wanted rate and PID controllers correct it.
5. A mixer calculates the pulse for each of the four ESCs.
6. Motors arm only with the throttle down and the frame level, and stop on lost radio, sensor failure or a tilt over 70°.

## Hardware

| Part | Qty |
|---|---|
| F450 frame | 1 |
| A2212 1000KV brushless motor | 4 |
| ESC 30 A | 4 |
| Propeller 10x4.5, pairs of CW and CCW | 2 |
| 3S LiPo 2200 mAh and balance charger | 1 |
| KK2.0 flight controller (version A) | 1 |
| MPU6050 GY-521 (version B) | 1 |
| Arduino Nano | 2 |
| nRF24L01+ PA/LNA with AMS1117-3.3 module | 2 |
| Two-axis joystick module | 2 |
| Battery strap, landing gear, LiPo alarm | 1 |

### Version B: flight controller connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| nRF24L01+ PA/LNA | CE | D9 | `PIN_CE` |
| nRF24L01+ PA/LNA | CSN | D10 | `PIN_CSN` |
| Armed LED | + (220 ohm) | D8 | `PIN_LED` |
| 4 x ESC signal | ESC 4 | D6 | `PIN_ESC4` |
| 4 x ESC signal | ESC 3 | D5 | `PIN_ESC3` |
| 4 x ESC signal | ESC 2 | D4 | `PIN_ESC2` |
| 4 x ESC signal | ESC 1 | D3 | `PIN_ESC1` |

### Version A: receiver connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| nRF24L01+ PA/LNA | CE | D9 | `PIN_CE` |
| nRF24L01+ PA/LNA | CSN | D10 | `PIN_CSN` |
| KK2.0 receiver side | IN5 AUX | D7 | `PIN_AUX` |
| KK2.0 receiver side | IN4 RUD | D6 | `PIN_RUDDER` |
| KK2.0 receiver side | IN3 THR | D5 | `PIN_THROTTLE` |
| KK2.0 receiver side | IN2 ELE | D4 | `PIN_ELEVATOR` |
| KK2.0 receiver side | IN1 AIL | D3 | `PIN_AILERON` |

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

All connections, including power and ground: [pinout-arduino-fc.csv](hardware/pinout-arduino-fc.csv), [pinout-kk2-motors.csv](hardware/pinout-kk2-motors.csv), [pinout-kk2-receiver.csv](hardware/pinout-kk2-receiver.csv), [pinout-transmitter.csv](hardware/pinout-transmitter.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/quadcopter-kk2-arduino-architecture.svg)

The firmware is Arduino C++ for the Arduino Nano. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `transmitter/` | Joysticks, switches and radio |
| `receiver_kk2/` | Version A: radio to KK2.0 channels |
| `flight_controller/` | Version B: sensor, PID, mixer and ESC pulses |
| `control.h` | PID controller and quad X mixer |
| `packet.h` | Radio data shared by both sides |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Tools > Manage Libraries** install: `RF24`, `Servo`.
3. Select **Arduino Nano**. If the upload fails, choose **ATmega328P (Old Bootloader)**.
4. Upload `firmware/transmitter`, then either `firmware/receiver_kk2` (A) or `firmware/flight_controller` (B).
5. Follow [docs/SETUP.md](docs/SETUP.md) step by step with the **propellers removed**.

## Drawings and images

### Transmitter

![Transmitter wiring with two joysticks, switches and radio module](docs/wiring-transmitter.png)

### Version A: receiver to KK2.0

![Wiring from the Arduino receiver to the KK2.0 board](docs/wiring-kk2-receiver.png)

### Version A: KK2.0 to ESCs

![Wiring from the KK2.0 board to four ESCs and motors](docs/wiring-kk2-motors.png)

### Version B: Arduino flight controller

![Wiring of the Arduino flight controller with MPU6050, radio and ESCs](docs/wiring-arduino-fc.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Learning how a flight controller works
- Comparing a ready-made and a self-written controller
- A base for experiments with PID tuning

## Limitations

- The PID values are untested starting points and must be tuned on a test stand.
- There is no altitude hold, GPS or return-to-home.
- The joystick springs to the middle, so letting go cuts the motors.
- Version B is for learning. Use version A for flying.

## Future improvements and variants

- **Faster processor:** Move version B to an STM32 or ESP32 for a higher loop rate
- **Altitude hold:** Add a BMP280 and a VL53L0X distance sensor
- **GPS:** For position hold use a ready autopilot such as ArduPilot

## Safety

- Spinning propellers cause serious cuts. Props go on last and come off first.
- PID values are untested starting points. Tune on a tether or test stand before free flight.
- The joystick springs back to the middle and the lower half means zero throttle: letting go cuts the motors. For real flying a radio with a non-springing throttle is better.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses. RF24 is GPL: if you distribute a compiled firmware file that contains it, GPL terms apply to that file.
