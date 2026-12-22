// Bicycle generator monitor - Arduino Nano
#pragma once
#include <Arduino.h>

constexpr uint8_t PIN_VOLT  = A0;  // battery voltage through a 5:1 divider (30k / 7.5k)
constexpr uint8_t PIN_AMP   = A1;  // ACS712-20A output
constexpr uint8_t PIN_HALL  = 2;   // A3144 hall sensor, one magnet on the rear wheel
constexpr uint8_t PIN_RELAY = 7;   // charge relay module (active LOW)
constexpr uint8_t PIN_LOAD  = 8;   // inverter / load relay module (active LOW)
constexpr uint8_t PIN_BUZZ  = 5;   // buzzer
// 16x2 I2C LCD: SDA = A4, SCL = A5
constexpr uint8_t LCD_ADDRESS = 0x27;  // some modules use 0x3F

constexpr float ADC_REF = 5.0f;        // measure the Nano 5V pin and correct this
constexpr float DIVIDER = 5.0f;
constexpr float AMP_MV  = 100.0f;      // ACS712: 5A=185, 20A=100, 30A=66 mV per ampere

// 12 V lead-acid limits
constexpr float CHARGE_STOP = 14.4f, CHARGE_RESUME = 13.2f;
constexpr float LOAD_STOP   = 11.3f, LOAD_RESUME   = 12.4f;
constexpr float WHEEL_CIRCUMFERENCE_M = 2.10f;  // 26 inch wheel
