// Arduino-only flight controller (no KK2.0) - Arduino Nano + MPU6050 + nRF24L01
#pragma once
#include <Arduino.h>

// ESC signals. All four must stay on PORTD (D2..D7): they are switched together.
constexpr uint8_t PIN_ESC1 = 3;  // front left,  CW
constexpr uint8_t PIN_ESC2 = 4;  // front right, CCW
constexpr uint8_t PIN_ESC3 = 5;  // rear right,  CW
constexpr uint8_t PIN_ESC4 = 6;  // rear left,   CCW
constexpr uint8_t PIN_LED  = 8;  // armed indicator
constexpr uint8_t PIN_CE   = 9;
constexpr uint8_t PIN_CSN  = 10;
// nRF24L01 hardware SPI: MOSI = D11, MISO = D12, SCK = D13
// MPU6050 I2C: SDA = A4, SCL = A5

constexpr uint16_t LOOP_US = 4000;             // 250 Hz
constexpr unsigned long LINK_TIMEOUT = 400;    // ms
constexpr int PULSE_IDLE = 1080;               // props turn slowly when armed
constexpr int PULSE_MAX  = 1900;
constexpr int THROTTLE_CEILING = 1700;         // leaves headroom for stabilisation

constexpr float MAX_ANGLE = 25.0f;             // degrees at full stick
constexpr float MAX_YAW_RATE = 120.0f;         // degrees per second
constexpr float ANGLE_GAIN = 4.0f;             // angle error -> wanted rate

// Rate PID starting values. MUST be tuned on your own frame, props off first.
constexpr float KP_RP = 0.9f, KI_RP = 0.6f, KD_RP = 0.012f;
constexpr float KP_Y  = 2.0f, KI_Y  = 0.8f, KD_Y  = 0.0f;
