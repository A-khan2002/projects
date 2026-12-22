// Power-factor maths, independent of the ESP8266 (tested on a PC).
#pragma once
#include <math.h>
#include <stdint.h>

constexpr float PF_PI = 3.14159265f;

// Delay between voltage and current edges -> phase angle in radians. + = lagging.
inline float phaseAngle(int32_t delayUs, float hz) {
  float period = 1e6f / hz, d = fmodf((float)delayUs, period);
  if (d > period / 2) d -= period;
  if (d < -period / 2) d += period;
  return 2.0f * PF_PI * d / period;
}

inline float capacitorVar(float microfarad, float volts, float hz) {
  return 2.0f * PF_PI * hz * microfarad * 1e-6f * volts * volts;
}

struct CapChoice { uint8_t mask; float pf; };

// p, q: what the SUPPLY sees now (q includes the capacitors already connected).
// Tries all eight combinations and returns the one with the best power factor,
// never going more than slightly leading (over-correction).
inline CapChoice chooseCapacitors(float p, float q, uint8_t connected,
                                  const float capUf[3], float volts, float hz) {
  float loadQ = q;
  for (uint8_t i = 0; i < 3; i++) if (connected & (1 << i)) loadQ += capacitorVar(capUf[i], volts, hz);
  CapChoice best = {0, 0};
  float bestAbs = 1e9f;
  for (uint8_t m = 0; m < 8; m++) {
    float left = loadQ;
    for (uint8_t i = 0; i < 3; i++) if (m & (1 << i)) left -= capacitorVar(capUf[i], volts, hz);
    if (m != 0 && left < -0.1f * p) continue;
    if (fabsf(left) < bestAbs) {
      bestAbs = fabsf(left);
      best.mask = m;
      best.pf = p > 0 ? p / sqrtf(p * p + left * left) : 1.0f;
    }
  }
  return best;
}
