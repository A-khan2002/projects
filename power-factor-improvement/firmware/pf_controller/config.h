// Power-factor controller pin map - NodeMCU ESP8266.  LOW-VOLTAGE (12 V AC) MODEL ONLY.
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_ZC_V = D5;   // voltage zero-cross comparator output
constexpr uint8_t PIN_ZC_I = D6;   // current zero-cross comparator output
constexpr uint8_t PIN_AMP  = A0;   // ACS712-5A through a 10k / 20k divider
constexpr uint8_t PIN_C1   = D7;   // MOC3041 -> BT136 -> capacitor 1
constexpr uint8_t PIN_C2   = D8;   // capacitor 2 (D8 is low at boot: safe)
constexpr uint8_t PIN_C3   = D0;   // capacitor 3, wired active-LOW (D0 is high at boot)
// 16x2 I2C LCD: SCL = D1, SDA = D2
constexpr uint8_t LCD_ADDRESS = 0x27;

constexpr float LINE_HZ  = 50.0f;
constexpr float V_RMS    = 12.0f;       // measure your receiving-end voltage and set it here
constexpr float CAP_UF[3] = {47.0f, 100.0f, 220.0f};  // non-polar AC capacitors
// ACS712-5A = 185 mV/A; divider x 2/3; NodeMCU A0 full scale 3.3 V
constexpr float AMPS_PER_COUNT = 3.3f / 1024.0f / (0.185f * 2.0f / 3.0f);

constexpr char AP_NAME[] = "PowerFactor";
constexpr char AP_PASS[] = "change-me-123";
