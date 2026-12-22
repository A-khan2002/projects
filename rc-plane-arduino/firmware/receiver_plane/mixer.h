// Elevon mixing, independent of Arduino so it can be tested on a PC.
#pragma once

struct Surfaces { int left; int right; };  // -500..500, + = trailing edge UP

inline int limit500(int v) { return v > 500 ? 500 : (v < -500 ? -500 : v); }

// Nose up: both trailing edges rise. Roll right: right rises, left drops.
inline Surfaces mixElevons(int pitch, int roll) {
  return {limit500(pitch - roll), limit500(pitch + roll)};
}

// -500..500 command -> servo pulse in microseconds
inline int surfacePulse(int command, bool reverse, int trim, int travel) {
  int offset = (int)((long)limit500(command) * travel / 500);
  return 1500 + trim + (reverse ? -offset : offset);
}
