// Lower-limb exoskeleton pin map - NUCLEO-F103RB (STM32F103RB)
#pragma once
#include <Arduino.h>

// EMG sensor outputs (0..3.3 V envelope)
constexpr uint32_t PIN_EMG_QUAD = PA0;  // A0, quadriceps
constexpr uint32_t PIN_EMG_HAM  = PA1;  // A1, hamstring

// IBT-2 drivers: RPWM = extend (stand up), LPWM = flex (sit down)
constexpr uint32_t PIN_LHIP_R  = PA8;   // D7
constexpr uint32_t PIN_LHIP_L  = PA9;   // D8
constexpr uint32_t PIN_RHIP_R  = PA10;  // D2
constexpr uint32_t PIN_RHIP_L  = PA11;  // CN10 pin 14
constexpr uint32_t PIN_LKNEE_R = PA6;   // D12
constexpr uint32_t PIN_LKNEE_L = PA7;   // D11
constexpr uint32_t PIN_RKNEE_R = PB0;   // A3
constexpr uint32_t PIN_RKNEE_L = PB1;   // CN10 pin 24
constexpr uint32_t PIN_ENABLE  = PB5;   // D4, all R_EN / L_EN pins together

constexpr uint32_t PIN_ESTOP   = PA4;   // A2, normally-closed button to GND
constexpr uint32_t PIN_SIT     = PC13;  // blue on-board button: hold to sit down
constexpr uint32_t PIN_STATUS  = PA5;   // D13, on-board LED
// Two LSM9DS1 on I2C1: SCL = PB8 (D15), SDA = PB9 (D14)
constexpr uint8_t IMU_THIGH = 0x6B;     // SDO_AG high
constexpr uint8_t IMU_SHANK = 0x6A;     // SDO_AG low

constexpr float GYRO_SIGN = 1.0f;       // set to -1 if the angle first jumps the wrong way

constexpr float LOOP_DT = 0.01f;            // 100 Hz control loop
constexpr int   PWM_FULL = 1000;
constexpr float DUTY_LIMIT = 0.35f;         // start low; raise only after bench tests
constexpr float SIT_DUTY = 0.20f;           // slow, constant sitting speed
constexpr float EMG_ON = 0.30f, EMG_OFF = 0.18f;   // fraction of calibrated range
constexpr float PHASE_TOLERANCE = 6.0f;     // degrees
constexpr float MAX_JOINT_RATE = 120.0f;    // deg/s, faster = fault
constexpr float KP = 0.020f, KI = 0.004f, KD = 0.0015f;  // duty per degree; TUNE on bench
