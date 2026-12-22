// Smart motion light pin map - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_IR    = 2;    // IR obstacle sensor OUT (LOW = object)
constexpr uint8_t PIN_PIR   = 3;    // HC-SR501 OUT (HIGH = motion)
constexpr uint8_t PIN_RELAY = 4;    // lamp relay module (active LOW)
constexpr uint8_t PIN_BUZZ  = 5;
constexpr uint8_t PIN_SEG_A = 6;    // common-cathode digit, 220 ohm in every segment
constexpr uint8_t PIN_SEG_B = 7;
constexpr uint8_t PIN_SEG_C = 8;
constexpr uint8_t PIN_SEG_D = 9;
constexpr uint8_t PIN_SEG_E = 10;
constexpr uint8_t PIN_SEG_F = 11;
constexpr uint8_t PIN_SEG_G = 12;
constexpr uint8_t PIN_LDR   = A0;   // LDR to 5V, 10k to GND

constexpr int DARK_BELOW = 350;                  // LDR reading
constexpr unsigned long HOLD_MS = 30000;         // light stays on after the last motion
