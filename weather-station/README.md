# Wi-Fi Weather Station

Temperature, humidity, dew point, air pressure, light and rain on a web page, with a 24-hour temperature graph and a simple outlook from the pressure trend.

![Illustration of the weather station: sensors connected to a NodeMCU that serves a web page](assets/images/weather-station-illustration.png)

*Illustration of the parts and data flow. Not a photo of a built station.*

**[Project page](https://a-khan2002.github.io/projects/weather-station/)** · Part of the [embedded projects collection](../README.md)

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
- [License](#license)

## Overview

The station measures temperature, humidity, air pressure, light and rain, and calculates dew point and sea-level pressure. It serves its own page in your home network, so no cloud account is needed.

## Features

- Web page at `http://weather.local`, no cloud account
- `/data.json` for other projects
- Rain plate is powered only while reading, so it corrodes slowly
- A failed sensor is shown as "sensor?", never as a false value

## How it works

1. Every 5 seconds the NodeMCU reads the DHT22, BMP280, light sensor and rain module.
2. Dew point uses the Magnus formula. Pressure is corrected to sea level with your altitude.
3. The rain plate is powered for about 20 ms per reading, which slows corrosion.
4. Every 5 minutes one point is saved. 288 points give a 24-hour graph.
5. The pressure change over 3 hours gives a simple outlook: improving, steady, rain likely or storm possible.
6. The page is at `http://weather.local`, with data at `/data.json` and `/history.json`.

## Hardware

| Part | Qty |
|---|---|
| NodeMCU ESP8266 | 1 |
| DHT22 | 1 |
| BMP280 module | 1 |
| Rain sensor module with plate | 1 |
| LDR and 10k resistor | 1 |
| 10k resistor for the DHT22 | 1 |
| Ventilated white sensor cover | 1 |

### Signal connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| Light sensor (LDR) | middle | A0 | `PIN_LDR` |
| DHT22 | DATA | D5 | `PIN_DHT` |
| Rain sensor module | DO | D6 | `PIN_RAIN` |
| Rain sensor module | VCC | D7 | `PIN_RAIN_POWER` |

All connections, including power and ground: [pinout.csv](hardware/pinout.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/weather-station-architecture.svg)

The firmware is Arduino C++ for the NodeMCU ESP8266. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `weather_station.ino` | Sensors, history and web server |
| `config.h` | Pins, altitude, Wi-Fi, intervals |
| `meteo.h` | Dew point, sea-level pressure, outlook |
| `web_page.h` | Web page stored in flash |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Add the ESP8266 board package (`https://arduino.esp8266.com/stable/package_esp8266com_index.json` in **Preferences > Additional boards manager URLs**) and select **NodeMCU 1.0 (ESP-12E Module)**.
3. In **Tools > Manage Libraries** install: `DHT sensor library`, `Adafruit Unified Sensor`, `Adafruit BMP280 Library`.
4. Set Wi-Fi name, password and `ALTITUDE_M` in `config.h`. Do not upload your real password to GitHub.
5. Upload `firmware/weather_station`. The Serial Monitor (115200) prints the address.

Every connection as a table: [pinout.csv](hardware/pinout.csv). SVG versions of the drawings are in `docs/`.

## Drawings and images

### Web page of the station (screenshot with simulated values)

![Weather station web page with sensor values and a 24-hour temperature graph](assets/images/weather-station-web-page.webp)

### Wiring diagram

![Wiring diagram of NodeMCU, DHT22, BMP280, rain module and light sensor](docs/wiring.png)

SVG versions of the drawings are in `docs/`.

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Local weather for home, garden or school
- Data source for the Raspberry Pi dashboard
- Learning sensors, JSON and small web servers

## Limitations

- The outlook is a simple rule from pressure change, not a weather forecast.
- The history is kept in memory and is lost when power is off.
- Rain is only reported as wet or dry, without an amount.
- The page has no login. Use it only in your home network.

## Future improvements and variants

- **Solar powered:** 18650 cell, TP4056 and deep sleep
- **Wind:** Hall-sensor anemometer on an ESP32
- **Offline logger:** Arduino Nano with an SD card

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
