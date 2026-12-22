// Radio packet shared by transmitter and receiver. Keep both copies identical.
#pragma once
#include <stdint.h>

struct __attribute__((packed)) ControlPacket {
  int16_t throttle;  //    0..1000
  int16_t roll;      // -500..500  (right +)
  int16_t pitch;     // -500..500  (nose up +)
  int16_t yaw;       // -500..500  (right +)
  uint8_t armed;     // 1 = motor allowed
  uint8_t aux;       // spare switch
};

constexpr uint8_t RADIO_CHANNEL = 108;          // above most Wi-Fi traffic
constexpr uint8_t RADIO_ADDRESS[6] = "PLN01";   // change this so two models do not clash
