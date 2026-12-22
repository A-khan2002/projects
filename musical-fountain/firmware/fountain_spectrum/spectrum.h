// Goertzel filter: strength of one frequency without a full FFT. Testable on a PC.
#pragma once
#include <math.h>
#include <stdint.h>

inline float toneLevel(const int16_t *x, uint8_t n, float freq, float sampleRate) {
  float k = 2.0f * cosf(2.0f * 3.14159265f * freq / sampleRate), s1 = 0, s2 = 0;
  for (uint8_t i = 0; i < n; i++) { float s = x[i] + k * s1 - s2; s2 = s1; s1 = s; }
  float power = s1 * s1 + s2 * s2 - k * s1 * s2;
  return sqrtf(power > 0 ? power : 0) * 2.0f / n;   // = amplitude in ADC counts
}

// Automatic gain: 0..1 relative to the recent maximum of that band.
struct BandLevel {
  float peak = 0, smooth = 0;
  float update(float level, float silence) {
    peak *= 0.995f;
    if (level > peak) peak = level;
    float v = (level > silence && peak > 0) ? level / peak : 0;
    smooth = v > smooth ? v : smooth * 0.75f;       // jump up fast, fall slowly
    return smooth;
  }
};
