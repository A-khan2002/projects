// Weather station pin map - NodeMCU ESP8266
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_DHT  = D5;   // DHT22 data
constexpr uint8_t PIN_RAIN = D6;   // rain module DO (LOW = wet)
constexpr uint8_t PIN_RAIN_POWER = D7;  // powers the rain plate only while measuring
constexpr uint8_t PIN_LDR  = A0;   // light sensor divider
// BMP280 I2C: SCL = D1, SDA = D2
constexpr uint8_t BMP_ADDRESS = 0x76;   // some boards use 0x77

constexpr float ALTITUDE_M = 330.0f;    // your height above sea level
constexpr char WIFI_NAME[] = "your-wifi-name";
constexpr char WIFI_PASS[] = "your-wifi-password";
constexpr unsigned long SAMPLE_MS = 5000;
constexpr uint16_t HISTORY = 288;       // one point per 5 minutes = 24 hours
