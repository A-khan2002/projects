# Power-Factor Improvement

A low-voltage model of a transmission line. A NodeMCU measures the phase angle between voltage and current and switches the best capacitor combination; a Python tool solves the real long line with the rigorous (hyperbolic) method.

![Wooden box prototype with transparent lid, project sheet and three toggle switches](images/prototype-front.jpg)

*Photo of the prototype box. A name on the sheet is blurred.*

**[Project page](https://a-khan2002.github.io/projects/power-factor-improvement/)** · Part of the [embedded projects collection](../README.md)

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
- [Team](#team)
- [License](#license)

## Overview

Inductive loads make the current lag behind the voltage, which wastes line capacity. This 12 V AC model measures that phase angle and connects the best combination of three capacitors. A separate Python tool calculates real long transmission lines with the rigorous hyperbolic method.

## Features

- Tests all eight capacitor combinations and avoids over-correction
- Shows power factor and current on the LCD and as JSON over Wi-Fi
- `tools/long_line.py`: ABCD constants, sending-end voltage, efficiency, regulation and required capacitor bank

## How it works

1. Two comparator channels turn the zero crossings of voltage and current into digital edges.
2. The NodeMCU measures the time between the edges and calculates the phase angle.
3. An ACS712 sensor gives the RMS current over 100 ms.
4. Once per second the program tests all eight combinations of 47, 100 and 220 µF and avoids over-correction.
5. It switches only when the power factor improves by more than 0.02. With no load, all capacitors are removed.
6. The result appears on the LCD and as JSON at `/data.json` on the board's own Wi-Fi network.

## Hardware

| Part | Qty |
|---|---|
| Isolating transformer 230 V to 12 V, 2 A, enclosed and fused | 1 |
| NodeMCU ESP8266 | 1 |
| ACS712-5A module | 1 |
| LM393 comparator with 10k resistors and clamp diodes | 1 |
| MOC3043 opto-triac | 3 |
| BT136 triac | 3 |
| Non-polar AC capacitor 47, 100 and 220 µF | 1 |
| 330 ohm, 100 ohm, 1 ohm 2 W, 1k resistors | 3 |
| 16x2 LCD with I2C backpack | 1 |
| Line model: 0.5 ohm 5 W, 2 mH choke, capacitors | 1 |
| R and RL loads with toggle switches | 3 |

### Signal connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| ACS712-5A | OUT | A0 | `PIN_AMP` |
| Capacitor 3: MOC3043 | LED − | D0 | `PIN_C3` |
| Voltage zero-cross | LM393 out 1 | D5 | `PIN_ZC_V` |
| Current zero-cross | LM393 out 2 | D6 | `PIN_ZC_I` |
| Capacitor 1: MOC3043 | LED + (330 ohm) | D7 | `PIN_C1` |
| Capacitor 2: MOC3043 | LED + (330 ohm) | D8 | `PIN_C2` |

All connections, including power and ground: [pinout.csv](hardware/pinout.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/power-factor-improvement-architecture.svg)

The firmware is Arduino C++ for the NodeMCU ESP8266. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `pf_controller.ino` | Edge timing, current measurement, LCD, web server |
| `config.h` | Pins, frequency, voltage, capacitor values, Wi-Fi |
| `power_factor.h` | Phase angle and capacitor choice |
| `tools/long_line.py` | Long-line calculator: ABCD constants, efficiency, regulation, capacitor bank |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Add the ESP8266 board package (`https://arduino.esp8266.com/stable/package_esp8266com_index.json` in **Preferences > Additional boards manager URLs**) and select **NodeMCU 1.0 (ESP-12E Module)**.
3. In **Tools > Manage Libraries** install: `LiquidCrystal I2C`.
4. Measure your real 12 V AC value and set `V_RMS` in `config.h`.
5. Upload `firmware/pf_controller`. With only the R load the display must show a power factor near 1.00.
6. If a pure R load reads near -1 or 180 degrees, swap the two ACS712 current terminals.
7. Switch on the RL load and watch the capacitors engage.
8. Theory: `python3 tools/long_line.py --km 300 --kv 220 --mw 100 --pf 0.8 --target 0.95`

## Drawings and images

### Power circuit

![Circuit of the 12 V line model with capacitor bank and loads](docs/power-circuit.png)

### Controller wiring

![Wiring diagram of the NodeMCU, comparators, opto-triacs and LCD](docs/wiring.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
python3 -m unittest discover -s tests
```

The Python calculator tests were run on 23 December 2026: 4 of 4 passed.

## Applications

- Teaching reactive power and power-factor correction
- Demonstrating long-line theory with a physical model
- Comparing calculated and measured results in a laboratory

## Limitations

- Only for the isolated 12 V AC model, never for direct mains use.
- The edge timing assumes 50 Hz. For 60 Hz, changing `LINE_HZ` alone is not enough.
- Correction is in steps, so the power factor is improved but not always exactly 1.
- `V_RMS` is a fixed setting and is not measured.
- `AP_PASS` in `config.h` is a placeholder. Set your own before use.

## Future improvements and variants

- **Energy-meter chip:** A PZEM-004T measures power factor directly
- **Arduino Uno:** Same logic, without Wi-Fi
- **Smooth control:** Thyristor-controlled reactor instead of steps

## Safety

- Mains voltage exists at the transformer primary. Keep it closed, fused and earthed, and work with supervision.
- Discharge the capacitors before touching the circuit.

## Team

Muhammad Aamir, Mubashir Aslam and Abdullah Khan. Supervised by Dr. Yasir Muhammad.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
