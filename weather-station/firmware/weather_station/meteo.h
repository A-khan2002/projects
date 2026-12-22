// Weather formulas, tested on a PC.
#pragma once
#include <math.h>

// Magnus formula, degrees Celsius.
inline float dewPoint(float t, float rh) {
  float g = logf(rh / 100.0f) + 17.62f * t / (243.12f + t);
  return 243.12f * g / (17.62f - g);
}

// Station pressure -> pressure at sea level (hPa).
inline float seaLevelPressure(float hPa, float altitudeM) {
  return hPa / powf(1.0f - altitudeM / 44330.0f, 5.255f);
}

// Simple outlook from the 3-hour pressure change (hPa).
inline const char *outlook(float change3h) {
  if (change3h <= -3.0f) return "storm possible";
  if (change3h <= -1.2f) return "rain likely";
  if (change3h >= 1.2f) return "improving";
  return "steady";
}
