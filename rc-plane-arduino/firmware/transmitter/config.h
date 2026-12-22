// Hand-held transmitter pin map - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_THROTTLE = A0;  // left stick, up/down
constexpr uint8_t PIN_YAW      = A1;  // left stick, left/right
constexpr uint8_t PIN_PITCH    = A2;  // right stick, up/down
constexpr uint8_t PIN_ROLL     = A3;  // right stick, left/right
constexpr uint8_t PIN_ARM      = 2;   // toggle switch to GND
constexpr uint8_t PIN_AUX      = 3;   // toggle switch to GND
constexpr uint8_t PIN_LED      = 4;   // on = receiver acknowledges
constexpr uint8_t PIN_CE       = 9;
constexpr uint8_t PIN_CSN      = 10;
// nRF24L01 hardware SPI: MOSI = D11, MISO = D12, SCK = D13

// Flip to true if a stick works backwards.
constexpr bool REVERSE_THROTTLE = false;
constexpr bool REVERSE_YAW      = false;
constexpr bool REVERSE_PITCH    = false;
constexpr bool REVERSE_ROLL     = false;
constexpr int  DEAD_BAND = 12;        // of 1023, around stick centre
