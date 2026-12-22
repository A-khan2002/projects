# LED Matrix Wall Clock

A large red wall clock with two P10 panels, an Arduino Uno and a battery-backed DS3231 clock. It also shows a short message every minute.

![Wooden-framed red LED matrix clock showing 12:28 PM](images/clock.jpg)

*Photo of the clock.*

**[Project page](https://a-khan2002.github.io/projects/led-matrix-clock/)** · Part of the [embedded projects collection](../README.md)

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

Two 32x16 P10 panels form a 64x16 pixel display that is readable from across a room. A battery-backed DS3231 module keeps the time when the power is off, and two buttons set the hour and minute.

## Features

- 12-hour display with AM / PM and blinking colon
- Set the time with two buttons
- Keeps time without power
- Own message and brightness in `config.h`

## How it works

1. The Arduino Uno reads the time from the DS3231 over I2C.
2. If the DS3231 lost its time, the clock starts from the PC time at which the sketch was compiled.
3. `time_text.h` turns 24-hour time into text such as `12:28 PM`.
4. The DMD2 library refreshes both panels over SPI.
5. In the last five seconds of every minute the clock shows your message (up to 10 characters).
6. SET selects hour, minute or run; UP increases the blinking value.

## Hardware

| Part | Qty |
|---|---|
| Arduino Uno | 1 |
| P10 red panel 32x16, HUB12 | 2 |
| DS3231 module with CR2032 | 1 |
| 5 V 6 A supply | 1 |
| 16-way flat cable | 2 |
| Push button | 2 |
| Wood or aluminium frame about 70 x 20 cm | 1 |

### Signal connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| P10 panel, HUB12 connector | CLK | D13 | `PIN_PANEL_CLK` |
| P10 panel, HUB12 connector | R | D11 | `PIN_PANEL_R` |
| P10 panel, HUB12 connector | nOE | D9 | `PIN_PANEL_OE` |
| P10 panel, HUB12 connector | SCLK / LAT | D8 | `PIN_PANEL_LAT` |
| P10 panel, HUB12 connector | B | D7 | `PIN_PANEL_B` |
| P10 panel, HUB12 connector | A | D6 | `PIN_PANEL_A` |
| UP button | 1 | D3 | `PIN_BUTTON_UP` |
| SET button | 1 | D2 | `PIN_BUTTON_SET` |

All connections, including power and ground: [pinout.csv](hardware/pinout.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/led-matrix-clock-architecture.svg)

The firmware is Arduino C++ for the Arduino Uno. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `matrix_clock.ino` | Reads the clock and buttons, draws text |
| `config.h` | Pins, number of panels, brightness, message |
| `time_text.h` | 12-hour time text |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Tools > Manage Libraries** install: `DMD2`, `RTClib`. If DMD2 is missing there, use **Sketch > Include Library > Add .ZIP** with the ZIP from [freetronics/DMD2](https://github.com/freetronics/DMD2).
3. Select **Arduino Uno** and upload `firmware/matrix_clock`. The clock takes the time of the PC on the first start.
4. SET button: hour, minute, run. UP button: increase.

## Drawings and images

### Wiring diagram

![Wiring diagram of Arduino Uno, DS3231, two buttons and P10 panel connector](docs/wiring.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Wall clock for a room, shop, classroom or workshop
- Short message sign
- Learning SPI displays and I2C clocks

## Limitations

- The DMD2 library fixes the panel pins.
- The display is one colour (red) and one line of text.
- There is no automatic daylight-saving change or internet time.

## Future improvements and variants

- **Internet time:** NodeMCU with NTP, never needs setting
- **Prayer times:** Store the daily timetable and show the next prayer
- **Temperature:** The DS3231 has a built-in sensor

## Safety

- Two panels can draw several amperes. Use thick wires directly from the supply.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.

DMD2 is licensed under the GPL. If you distribute a compiled firmware file that contains it, GPL terms apply to that file.
