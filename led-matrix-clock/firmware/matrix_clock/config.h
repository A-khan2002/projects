// P10 LED clock pin map - Arduino Uno. The DMD2 library fixes the panel pins below.
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_BUTTON_SET = 2;   // to GND: choose hour / minute / run
constexpr uint8_t PIN_BUTTON_UP  = 3;   // to GND: increase
constexpr uint8_t PIN_PANEL_A    = 6;   // HUB12 A
constexpr uint8_t PIN_PANEL_B    = 7;   // HUB12 B
constexpr uint8_t PIN_PANEL_LAT  = 8;   // HUB12 SCLK / LAT
constexpr uint8_t PIN_PANEL_OE   = 9;   // HUB12 nOE
constexpr uint8_t PIN_PANEL_R    = 11;  // HUB12 R (SPI data)
constexpr uint8_t PIN_PANEL_CLK  = 13;  // HUB12 CLK (SPI clock)
// DS3231 I2C: SDA = A4, SCL = A5

constexpr uint8_t PANELS = 2;           // 2 x 32x16 = 64x16 pixels
constexpr uint8_t BRIGHTNESS = 40;      // 0..255
constexpr char MESSAGE[] = "WELCOME";   // up to 10 characters, shown every minute
