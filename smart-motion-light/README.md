# Smart Motion Light

A lamp that switches on when something comes near. Two versions: only logic gates (no code), or an Arduino with darkness detection and countdown.

![CAD render of a circuit board with sensor, battery box and an upright lamp arm](images/cad-model.jpg)

*CAD render, not a photo.*

**[Project page](https://a-khan2002.github.io/projects/smart-motion-light/)** · Part of the [embedded projects collection](../README.md)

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

The lamp switches on when something comes near. The first version uses only logic gates, so it shows digital electronics without any code. The Arduino version adds a second sensor, works only in the dark and counts down on a seven-segment digit.

## Features

- **Logic version:** IR sensor, one 74HC00 NAND chip, relay, seven-segment 0 / 1
- **Arduino version:** IR + PIR, works only in the dark, countdown digit
- The lamp's own light cannot switch it off early

## How it works

1. **Logic version:** the IR sensor output goes to NAND gates of a 74HC00, which switch the relay and show 0 or 1 on the digit.
2. **Arduino version:** the IR sensor or the PIR sensor reports motion.
3. The lamp switches on only when the light sensor reads below `DARK_BELOW`.
4. It stays on for 30 seconds after the last motion. The digit counts from 9 to 0.
5. Darkness is checked only when switching on, so the lamp's own light cannot switch it off.

## Hardware

| Part | Qty |
|---|---|
| IR obstacle sensor module | 1 |
| Relay 5 V | 1 |
| 74HC00, BC547, 1N4007, 1k resistors (logic version) | 1 |
| Common-cathode seven-segment digit | 1 |
| Arduino Nano (Arduino version) | 1 |
| HC-SR501 PIR sensor | 1 |
| LDR, 10k and seven 220 ohm resistors | 1 |
| Buzzer | 1 |
| 12 V LED lamp and supply | 1 |

### Arduino version connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| Light sensor (LDR) | middle | A0 | `PIN_LDR` |
| 7-segment digit | g | D12 | `PIN_SEG_G` |
| 7-segment digit | f | D11 | `PIN_SEG_F` |
| 7-segment digit | e | D10 | `PIN_SEG_E` |
| 7-segment digit | d | D9 | `PIN_SEG_D` |
| 7-segment digit | c | D8 | `PIN_SEG_C` |
| 7-segment digit | b | D7 | `PIN_SEG_B` |
| 7-segment digit | a | D6 | `PIN_SEG_A` |
| Buzzer | + | D5 | `PIN_BUZZ` |
| Lamp relay | IN | D4 | `PIN_RELAY` |
| PIR HC-SR501 | OUT | D3 | `PIN_PIR` |
| IR obstacle sensor | OUT | D2 | `PIN_IR` |

All connections, including power and ground: [pinout-arduino.csv](hardware/pinout-arduino.csv), [pinout-logic-gates.csv](hardware/pinout-logic-gates.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/smart-motion-light-architecture.svg)

The firmware is Arduino C++ for the Arduino Nano. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `motion_light.ino` | Sensors, relay, buzzer and digit |
| `config.h` | Pins, darkness threshold, hold time |
| `light_logic.h` | On / off decision and countdown |

## Installation, setup and running

1. **Logic version:** build the first diagram on a breadboard. No programming.
2. **Arduino version:** Install the [Arduino IDE](https://www.arduino.cc/en/software). Select **Arduino Nano**. If the upload fails, choose **ATmega328P (Old Bootloader)**.
3. Upload `firmware/motion_light`. No extra library is needed.
4. Adjust `DARK_BELOW` and `HOLD_MS` in `config.h`. Give the PIR one minute to warm up.

## Drawings and images

### Logic-gate version

![Wiring of the logic-gate version with 74HC00, transistor and relay](docs/wiring-logic-gates.png)

### Arduino version

![Wiring of the Arduino version with IR, PIR, light sensor, relay and digit](docs/wiring-arduino.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Corridor, cupboard or stair light
- Teaching the same task with logic gates and with code
- A first project with sensors and relays

## Limitations

- The logic version has no darkness check and no hold time.
- The PIR sensor needs about one minute to warm up.
- The darkness threshold must be adjusted for each room.
- The diagrams are for a 12 V lamp only.

## Future improvements and variants

- **Radar:** RCWL-0516 sees through thin plastic
- **Battery:** Tiny ATtiny85 version with sleep mode
- **Smart home:** ESP8266 with MQTT

## Safety

- Diagrams show a 12 V lamp. Mains lamps must be wired by a qualified person.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
