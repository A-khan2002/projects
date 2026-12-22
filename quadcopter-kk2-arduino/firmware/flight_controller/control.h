// PID and motor mixing, independent of Arduino so it can be tested on a PC.
#pragma once

inline float limitTo(float v, float m) { return v > m ? m : (v < -m ? -m : v); }

struct Pid {
  float kp, ki, kd;
  float integral = 0, lastMeasured = 0;
  Pid(float p, float i, float d) : kp(p), ki(i), kd(d) {}
  void reset(float measured) { integral = 0; lastMeasured = measured; }
  // Derivative acts on the measurement, so stick movements cause no kick.
  float update(float target, float measured, float dt) {
    float error = target - measured;
    integral = limitTo(integral + ki * error * dt, 150.0f);
    float d = -kd * (measured - lastMeasured) / dt;
    lastMeasured = measured;
    return limitTo(kp * error + integral + d, 300.0f);
  }
};

struct Motors { float m[4]; };  // microseconds: front-left, front-right, rear-right, rear-left

// Signs: roll right +, nose up +, yaw right (clockwise from above) +.
// FL and RR spin CW, FR and RL spin CCW. A CCW prop pushes the frame clockwise.
inline Motors mixQuadX(float throttle, float roll, float pitch, float yaw,
                       float low, float high) {
  Motors o = {{throttle + roll + pitch - yaw,
               throttle - roll + pitch + yaw,
               throttle - roll - pitch - yaw,
               throttle + roll - pitch + yaw}};
  for (float &v : o.m) v = v < low ? low : (v > high ? high : v);
  return o;
}
