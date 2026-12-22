# Bicycle Power Generator

Pedalling turns a DC motor that charges a 12 V battery. An Arduino Nano shows voltage, current, power, energy and speed, and protects the battery.

![Drawing of a bicycle on a stand driving a DC motor by belt, with diode, monitor, battery and inverter](docs/mechanical-layout.png)

*Drawing of the mechanical layout and energy path.*

**[Project page](https://a-khan2002.github.io/projects/bicycle-power-generator/)** · Part of the [embedded projects collection](../README.md)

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

A bicycle on a rear-wheel stand drives a 24 V DC motor through a belt. The motor works as a generator and charges a 12 V lead-acid battery through a Schottky diode. An Arduino Nano measures what is happening, shows it on an LCD and switches two relays: one for charging and one for the load.

## Features

- Live volts, amps, watts, watt-hours and km/h on a 16x2 LCD
- Stops charging at 14.4 V, disconnects the load at 11.3 V
- CSV log over USB, readable by the Raspberry Pi dashboard project of this series
- Hysteresis on both relays, so they do not chatter

## How it works

1. The rear wheel turns the motor by belt, and the diode lets current flow only toward the battery.
2. Every 0.5 s the Nano averages 64 readings of battery voltage and of the ACS712 current sensor.
3. A hall sensor and a wheel magnet give rpm and km/h, calculated with a wheel circumference of 2.10 m.
4. Charging stops at 14.4 V and starts again at 13.2 V.
5. The load is disconnected at 11.3 V and reconnected at 12.4 V.
6. Voltage, current, power, energy and speed go to the LCD and, as CSV at 9600 baud, to USB.

## Hardware

| Part | Qty |
|---|---|
| Bicycle and rear-wheel stand | 1 |
| 24 V 250 W DC motor MY1016 or similar, with 6 cm pulley | 1 |
| Drive belt around the rear tyre or rim | 1 |
| Schottky diode 20 A 45 V or higher, with heat sink | 1 |
| 12 V sealed lead-acid battery 7-18 Ah | 1 |
| Arduino Nano | 1 |
| ACS712-20A module | 1 |
| 5 V relay module | 2 |
| 16x2 LCD with I2C backpack | 1 |
| A3144 hall sensor and magnet | 1 |
| 30k and 7.5k 1 % resistors (or 0-25 V sensor module) | 1 |
| LM2596 converter | 1 |
| Fuses 15 A with holders | 2 |
| Inverter 12 V to 230 V, 150-300 W | 1 |
| Buzzer | 1 |

### Signal connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| Battery voltage divider | middle | A0 | `PIN_VOLT` |
| ACS712-20A | OUT | A1 | `PIN_AMP` |
| Load relay | IN | D8 | `PIN_LOAD` |
| Charge relay | IN | D7 | `PIN_RELAY` |
| Buzzer | + | D5 | `PIN_BUZZ` |
| Hall sensor A3144 | OUT | D2 | `PIN_HALL` |

All connections, including power and ground: [pinout.csv](hardware/pinout.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/bicycle-power-generator-architecture.svg)

The firmware is Arduino C++ for the Arduino Nano. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `bike_monitor.ino` | Measurement loop, relays, LCD and CSV output |
| `config.h` | Pins, sensor scale, battery limits, wheel size |
| `energy.h` | Voltage, current and speed formulas and the hysteresis switch |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **Tools > Manage Libraries** install: `LiquidCrystal I2C`.
3. Select **Arduino Nano**. If the upload fails, choose **ATmega328P (Old Bootloader)**.
4. Set the LM2596 to 5.0 V **before** connecting the Nano.
5. Upload `firmware/bike_monitor`. Compare the voltage with a multimeter and correct `ADC_REF`.
6. Pedal slowly without the battery and check that the diode output is positive.
7. Connect the battery through the fuse and pedal.

## Drawings and images

### Wiring diagram

![Wiring diagram of the Arduino Nano, current sensor, relays, LCD, hall sensor and buzzer](docs/wiring.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Showing how mechanical work becomes stored electrical energy
- Exercise bike that charges small devices
- Teaching battery protection and energy measurement

## Limitations

- The voltage limits are for 12 V lead-acid batteries only.
- Voltage accuracy depends on `ADC_REF`, which must be measured on your own board.
- Energy (Wh) is counted from power-up and is not saved.

## Future improvements and variants

- **Direct USB charging:** Replace the inverter with a 12 V USB car charger: far less loss
- **Better charging:** A buck-boost MPPT charger instead of the relay
- **Wi-Fi:** Use a NodeMCU and an INA226 sensor

## Safety

- Cover the belt and pulley with a guard.
- The inverter output is mains voltage and is dangerous.
- An unloaded motor can exceed 25 V. Measure only on the battery side of the diode.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
