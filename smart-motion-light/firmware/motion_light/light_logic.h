// Decides when the lamp is on. Tested on a PC.
#pragma once

class MotionLight {
 public:
  bool on = false;
  // Darkness is checked only when switching ON, so the lamp's own light cannot switch it off.
  bool update(bool motion, bool dark, unsigned long now, unsigned long hold) {
    if (motion && (on || dark)) { on = true; last_ = now; }
    else if (on && now - last_ >= hold) on = false;
    return on;
  }
  // Remaining time as a digit 9..0 for the seven-segment display.
  int digit(unsigned long now, unsigned long hold) const {
    if (!on) return 0;
    unsigned long left = hold - (now - last_);
    return (int)((left * 9 + hold - 1) / hold);
  }
 private:
  unsigned long last_ = 0;
};
