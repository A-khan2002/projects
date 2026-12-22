// Aircraft receiver pin map - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_ESC    = 3;   // ESC signal
constexpr uint8_t PIN_LEFT   = 5;   // left elevon  (trainer: aileron servo)
constexpr uint8_t PIN_RIGHT  = 6;   // right elevon (trainer: elevator servo)
constexpr uint8_t PIN_RUDDER = 7;   // optional rudder servo
constexpr uint8_t PIN_CE     = 9;
constexpr uint8_t PIN_CSN    = 10;
// nRF24L01 hardware SPI: MOSI = D11, MISO = D12, SCK = D13

// true  = delta / flying wing: two elevons mixed from pitch + roll
// false = conventional trainer: LEFT = aileron, RIGHT = elevator
constexpr bool ELEVON_MIX = true;

constexpr bool REVERSE_LEFT   = false;
constexpr bool REVERSE_RIGHT  = true;   // mirrored servo on the other wing
constexpr bool REVERSE_RUDDER = false;

constexpr int TRIM_LEFT = 0, TRIM_RIGHT = 0, TRIM_RUDDER = 0;  // microseconds
constexpr int SURFACE_TRAVEL = 350;            // +/- microseconds from 1500
constexpr unsigned long LINK_TIMEOUT = 500;    // ms without radio -> motor off
