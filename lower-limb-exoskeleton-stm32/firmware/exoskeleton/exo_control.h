// Control logic from the project paper, independent of the STM32 (tested on a PC).
#pragma once

inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// theta = a * (theta + gyro * dt) + (1 - a) * accelerometer angle
inline float complementary(float angle, float gyroRate, float accAngle, float dt, float a = 0.98f) {
  return a * (angle + gyroRate * dt) + (1.0f - a) * accAngle;
}

// Muscle activity 0..1 between the relaxed and the maximum-effort readings.
inline float muscleActivity(float adc, float rest, float maxEffort) {
  if (maxEffort - rest < 50.0f) return 0.0f;      // electrode off or not calibrated
  return clampf((adc - rest) / (maxEffort - rest), 0.0f, 1.0f);
}

struct JointAngles { float hip, knee; };          // degrees of flexion

// Sit-to-stand phases: seated, lift-off, mid-stance, standing.
constexpr JointAngles PHASES[4] = {{93, 90}, {60, 60}, {30, 30}, {0, 0}};

class SitToStand {
 public:
  int phase = 0;
  // Advances one phase only while the wearer keeps pushing and the joints have arrived.
  void update(float activity, JointAngles now, float on, float off, float tolerance) {
    if (activity > on) pushing_ = true;
    if (activity < off) pushing_ = false;
    if (pushing_ && phase < 3 && reached(now, tolerance)) phase++;
  }
  bool pushing() const { return pushing_; }
  JointAngles target() const { return PHASES[phase]; }
  // Start from the posture the wearer is really in.
  void syncTo(JointAngles now) {
    phase = 3;
    for (int i = 0; i < 4; i++) if (now.knee > PHASES[i].knee - 15.0f) { phase = i; break; }
    pushing_ = false;
  }
 private:
  bool pushing_ = false;
  bool reached(JointAngles n, float tol) const {
    JointAngles t = PHASES[phase];
    return n.hip <= t.hip + tol && n.knee <= t.knee + tol;
  }
};

struct JointPid {
  float integral = 0, last = 0;
  void reset(float angle) { integral = 0; last = angle; }
  // Positive output = extend (angle decreases). Output is duty, limited to +/-limit.
  float update(float target, float angle, float dt, float kp, float ki, float kd, float limit) {
    float error = angle - target;
    float d = (angle - last) / dt;
    last = angle;
    float trial = integral + ki * error * dt;
    float u = kp * error + trial + kd * d;
    if ((u < limit || error < 0) && (u > -limit || error > 0)) integral = trial;  // anti wind-up
    return clampf(kp * error + integral + kd * d, -limit, limit);
  }
};
