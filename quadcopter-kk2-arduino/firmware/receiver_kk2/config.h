// Radio receiver for the KK2.0 board - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_AILERON  = 3;  // -> KK2.0 receiver input 1
constexpr uint8_t PIN_ELEVATOR = 4;  // -> input 2
constexpr uint8_t PIN_THROTTLE = 5;  // -> input 3
constexpr uint8_t PIN_RUDDER   = 6;  // -> input 4
constexpr uint8_t PIN_AUX      = 7;  // -> input 5 (self-level on/off)
constexpr uint8_t PIN_CE       = 9;
constexpr uint8_t PIN_CSN      = 10;
// nRF24L01 hardware SPI: MOSI = D11, MISO = D12, SCK = D13

constexpr unsigned long LINK_TIMEOUT = 500;  // ms
