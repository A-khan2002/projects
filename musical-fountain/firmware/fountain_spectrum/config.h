// Version 2: three pumps follow bass / middle / treble - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_SOUND  = A0;  // MAX4466 microphone amplifier output
constexpr uint8_t PIN_BASS   = 3;   // logic-level MOSFET gates, PWM pins
constexpr uint8_t PIN_MID    = 9;
constexpr uint8_t PIN_TREBLE = 10;
constexpr uint8_t PIN_LED_R  = 5;   // RGB strip MOSFET gates
constexpr uint8_t PIN_LED_G  = 6;
constexpr uint8_t PIN_LED_B  = 11;

constexpr uint8_t SAMPLES = 128;
constexpr uint16_t SAMPLE_US = 125;   // 8 kHz sampling, 62.5 Hz per bin
constexpr uint8_t PUMP_MIN_PWM = 90;  // pump stalls below this
constexpr float SILENCE = 1.5f;       // raise if pumps move with no music
