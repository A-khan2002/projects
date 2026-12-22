# Embedded projects

Eleven electronics projects by Abdullah Khan, built around Arduino, ESP8266, STM32 and Raspberry Pi. Each folder is a complete project with its own source code, wiring diagrams, parts list, tests, README and licence.

**[Project website](https://a-khan2002.github.io/projects/)**

| Exoskeleton | LED matrix clock | RC plane |
|---|---|---|
| ![Exoskeleton prototype](lower-limb-exoskeleton-stm32/assets/images/lower-limb-exoskeleton-stm32.webp) | ![LED matrix clock showing 12:28 PM](led-matrix-clock/assets/images/led-matrix-clock.webp) | ![Cardboard model jet](rc-plane-arduino/assets/images/rc-plane-arduino.webp) |

## Projects

| Project | What it does | Board | Website |
|---|---|---|---|
| [Lower-Limb Exoskeleton (STM32)](lower-limb-exoskeleton-stm32/README.md) | A wearable frame that helps a person stand up | STM32 NUCLEO-F103RB | [Page](https://a-khan2002.github.io/projects/lower-limb-exoskeleton-stm32/) |
| [LED Matrix Wall Clock](led-matrix-clock/README.md) | A large red wall clock with two P10 panels, an Arduino Uno and a battery-backed DS3231 clock | Arduino Uno | [Page](https://a-khan2002.github.io/projects/led-matrix-clock/) |
| [RC Plane with Arduino Radio](rc-plane-arduino/README.md) | A home-made radio-controlled plane: Arduino Nano transmitter, Arduino Nano receiver and three airframe designs with dimensions | 2 x Arduino Nano | [Page](https://a-khan2002.github.io/projects/rc-plane-arduino/) |
| [Quadcopter: KK2.0 and Arduino](quadcopter-kk2-arduino/README.md) | One F450-size quadcopter, two ways to control it: a KK2.0 flight controller (recommended for flying) or a flight controller written from scratch on an Arduino Nano (for learning) | KK2.0 / Arduino Nano | [Page](https://a-khan2002.github.io/projects/quadcopter-kk2-arduino/) |
| [Power-Factor Improvement](power-factor-improvement/README.md) | A low-voltage model of a transmission line | NodeMCU ESP8266, Python | [Page](https://a-khan2002.github.io/projects/power-factor-improvement/) |
| [Musical Water Fountain](musical-fountain/README.md) | Water jets and lights that follow music | Arduino Nano | [Page](https://a-khan2002.github.io/projects/musical-fountain/) |
| [Wi-Fi Weather Station](weather-station/README.md) | Temperature, humidity, dew point, air pressure, light and rain on a web page, with a 24-hour temperature graph and a simple outlook from the pressure trend | NodeMCU ESP8266 | [Page](https://a-khan2002.github.io/projects/weather-station/) |
| [Raspberry Pi Project Dashboard](raspberry-pi-dashboard/README.md) | One web page for all projects: it collects data from Wi-Fi devices (JSON) and USB devices (CSV), stores it and raises alerts | Raspberry Pi, Python | [Page](https://a-khan2002.github.io/projects/raspberry-pi-dashboard/) |
| [Bicycle Power Generator](bicycle-power-generator/README.md) | Pedalling turns a DC motor that charges a 12 V battery | Arduino Nano | [Page](https://a-khan2002.github.io/projects/bicycle-power-generator/) |
| [Automatic Rose Drying Machine](rose-drying-machine/README.md) | Dries petals with gentle warm air | Arduino Nano | [Page](https://a-khan2002.github.io/projects/rose-drying-machine/) |
| [Smart Motion Light](smart-motion-light/README.md) | A lamp that switches on when something comes near | 74HC00 / Arduino Nano | [Page](https://a-khan2002.github.io/projects/smart-motion-light/) |

## 2WD robot cars

The robot cars are separate repositories:

- [2WD Wi-Fi Robot Car](https://github.com/A-khan2002/2WD-WiFi-Robot-Car) ([website](https://a-khan2002.github.io/2WD-WiFi-Robot-Car/))
- [2WD Autonomous Robot Car](https://github.com/A-khan2002/2WD-Autonomous-Robot-Car) ([website](https://a-khan2002.github.io/2WD-Autonomous-Robot-Car/))
- [2WD Competition Robot Car](https://github.com/A-khan2002/2WD-Competition-Robot-Car) ([website](https://a-khan2002.github.io/2WD-Competition-Robot-Car/))

## Getting started

```bash
git clone https://github.com/A-khan2002/projects.git
```

Open the folder of one project and follow its README. Most projects use the Arduino IDE; the dashboard needs only Python 3.

```text
<project>/
├── README.md      overview, build steps, tests, limitations
├── firmware/      Arduino code (app/ for the dashboard)
├── hardware/      parts list and pin tables as CSV
├── docs/          wiring diagrams and drawings
├── images/        photos or renders, where available
├── tests/         logic tests that run on a PC
├── assets/        website images
└── index.html     project page
```

## Status

The project notes report that the firmware compiles and its logic tests pass, but the firmware has not yet been run on the finished hardware. Each README explains the details, limitations and safety rules.

## References and licence

Every project folder contains an MIT licence. Libraries keep their own licences. Similar open-source projects used for comparison are listed in [REFERENCES.md](REFERENCES.md).
