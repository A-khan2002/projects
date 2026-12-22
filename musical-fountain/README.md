# Musical Water Fountain

Water jets and lights that follow music. Version 1 uses one pump and a relay; version 2 splits the sound into bass, middle and treble for three pumps.

![Water jet rising from a red basin at night](images/fountain.jpg)

*Photo of the fountain running.*

**[Project page](https://a-khan2002.github.io/projects/musical-fountain/)** · Part of the [embedded projects collection](../README.md)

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

A microphone listens to the music and the water follows it. Version 1 switches one pump with a relay on every beat. Version 2 splits the sound into bass, middle and treble, and drives three pumps and an RGB strip with PWM.

## Features

- **Version 1:** beat detection that adapts to the song volume
- **Version 2:** Goertzel frequency filters, no FFT library required
- Automatic gain for each band
- LED colours follow the same bands

## How it works

1. **Version 1** measures loudness over 25 ms and compares it with a slowly moving average.
2. A sound 1.6 times louder than the average counts as a beat: the pump switches on and red and blue LEDs alternate.
3. Minimum on and off times (180 ms and 120 ms) protect the relay.
4. **Version 2** records 128 samples at 8 kHz and removes the microphone offset.
5. Goertzel filters measure two tones in each band: 80 and 160 Hz, 400 and 800 Hz, 1800 and 3000 Hz.
6. Automatic gain scales each band to its recent maximum and sets pump speed and LED brightness.

## Hardware

| Part | Qty |
|---|---|
| Arduino Nano | 1 |
| Microphone module with analogue output (v1) or MAX4466 (v2) | 1 |
| 12 V submersible brushed DC pump | 3 |
| 5 V relay module (v1) | 1 |
| IRLZ44N MOSFET (v2) | 6 |
| 1N5819 diode (v2) / 1N4007 (v1) | 3 |
| 220 ohm and 10k resistors | 6 |
| Waterproof 12 V RGB strip | 1 |
| 12 V 5 A adapter | 1 |
| LM2596 converter | 1 |
| Basin about 60 cm wide, 10 mm tube, nozzles | 1 |

### Version 1 connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| Microphone module (LM393) | AO | A0 | `PIN_SOUND` |
| Blue LED | + (220 ohm) | D6 | `PIN_BLUE` |
| Red LED | + (220 ohm) | D5 | `PIN_RED` |
| 5 V relay module | IN | D4 | `PIN_PUMP` |

### Version 2 connections

| Part | Pin | Connect to | Name in code |
|---|---|---|---|
| MAX4466 microphone | OUT | A0 | `PIN_SOUND` |
| RGB strip blue | Gate | D11 | `PIN_LED_B` |
| Pump 3: treble | Gate | D10 | `PIN_TREBLE` |
| Pump 2: middle | Gate | D9 | `PIN_MID` |
| RGB strip green | Gate | D6 | `PIN_LED_G` |
| RGB strip red | Gate | D5 | `PIN_LED_R` |
| Pump 1: bass | Gate | D3 | `PIN_BASS` |

All connections, including power and ground: [pinout-basic.csv](hardware/pinout-basic.csv), [pinout-spectrum.csv](hardware/pinout-spectrum.csv).

## Software and architecture

![Block diagram of inputs, controller and outputs](assets/images/musical-fountain-architecture.svg)

The firmware is Arduino C++ for the Arduino Nano. Settings are in `config.h`, and the logic is in separate headers so it can be tested on a PC.

| File | Job |
|---|---|
| `fountain_basic/` | Version 1: beat detection, one relay |
| `fountain_spectrum/` | Version 2: three bands with PWM |
| `spectrum.h` | Goertzel filter and automatic gain |
| `config.h` (each version) | Pins, sensitivity, timing |

## Installation, setup and running

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select **Arduino Nano**. If the upload fails, choose **ATmega328P (Old Bootloader)**.
3. Set the LM2596 to 5.0 V before connecting the Nano.
4. Upload `firmware/fountain_basic` or `firmware/fountain_spectrum`. No extra library is needed.
5. Version 1: open **Serial Plotter** at 115200 and turn the module screw until music gives clear peaks.
6. Place the microphone near the speaker, not near the pumps.

## Drawings and images

### Basin layout of version 2

![Drawing of the basin with bass, middle and treble pumps and a control box](docs/basin-layout.png)

### Version 1 wiring

![Wiring diagram of version 1 with microphone, relay and two LEDs](docs/wiring-basic.png)

### Version 2 wiring

![Wiring diagram of version 2 with six MOSFETs](docs/wiring-spectrum.png)

SVG versions of the drawings are in `docs/`. Animation of the fountain: [fountain.gif](images/fountain.gif) (3.9 MB).

## Tests

The control logic runs on a PC without any hardware:

```bash
g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
```

## Applications

- Decoration for events and gardens
- Demonstrating sound frequencies in class
- Learning signal processing on a small microcontroller

## Limitations

- A microphone also hears speech, claps and pump noise.
- Version 1 has one pump and only two states: on and off.
- Pumps react more slowly than LEDs, so very fast beats blend together.

## Future improvements and variants

- **Audio cable:** Feed the music through a 3.5 mm jack instead of a microphone
- **Solenoid valves:** One strong pump and fast valves give sharper jumps
- **Raspberry Pi:** Play the song and run a prepared choreography

## Safety

- Keep every adapter above and away from the water, on an RCD-protected socket.
- Use only 12 V parts in the water. Do not run pumps dry.

## License

MIT, see [LICENSE](LICENSE). Libraries keep their own licenses.
