// Measurement maths, independent of Arduino so it can be tested on a PC.
#pragma once

inline float dividerVolts(float adc, float ref, float ratio) { return adc * ref / 1023.0f * ratio; }

inline float hallAmps(float adc, float zeroAdc, float ref, float mvPerAmp) {
  return (adc - zeroAdc) * ref * 1000.0f / 1023.0f / mvPerAmp;
}

inline float wheelRpm(unsigned long periodUs) { return periodUs ? 60.0e6f / periodUs : 0.0f; }

inline float roadSpeedKmh(float rpm, float circumferenceM) { return rpm * circumferenceM * 0.06f; }

// Switch with two thresholds so a relay never chatters.
struct Hysteresis {
  float offAt, onAt;
  bool on;
  // offAt > onAt: switch off when the value is HIGH (charging)
  // offAt < onAt: switch off when the value is LOW (load)
  bool update(float v) {
    if (offAt > onAt) { if (v >= offAt) on = false; else if (v <= onAt) on = true; }
    else              { if (v <= offAt) on = false; else if (v >= onAt) on = true; }
    return on;
  }
};
