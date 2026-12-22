// Version 1: one pump on a relay - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_SOUND = A0;  // analogue output (AO) of the microphone module
constexpr uint8_t PIN_PUMP  = 4;   // relay module, active LOW
constexpr uint8_t PIN_RED   = 5;   // red LED through 220 ohm
constexpr uint8_t PIN_BLUE  = 6;   // blue LED through 220 ohm

constexpr float SENSITIVITY = 1.6f;           // beat = this many times louder than average
constexpr int   NOISE_FLOOR = 12;             // ignore silence
constexpr unsigned long PUMP_MIN_ON = 180;    // ms, protects the relay from chattering
constexpr unsigned long PUMP_MIN_OFF = 120;
