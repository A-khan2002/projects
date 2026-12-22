// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/flight_controller/control.h"
int main() {
  Motors m = mixQuadX(1400, 50, 0, 0, 1080, 1900);   // roll right: left motors faster
  assert(m.m[0] > m.m[1] && m.m[3] > m.m[2]);
  m = mixQuadX(1400, 0, 50, 0, 1080, 1900);          // nose up: front motors faster
  assert(m.m[0] > m.m[3] && m.m[1] > m.m[2]);
  m = mixQuadX(1400, 0, 0, 50, 1080, 1900);          // yaw right: CCW motors (2, 4) faster
  assert(m.m[1] > m.m[0] && m.m[3] > m.m[2]);
  m = mixQuadX(1890, 300, 300, 300, 1080, 1900);
  for (float v : m.m) assert(v >= 1080 && v <= 1900);

  // Closed loop with a simple rotating body: a 20 degree tilt must settle to level.
  Pid pid(0.9f, 0.6f, 0.012f);
  float angle = 20, rate = 0, worst = 0;
  pid.reset(0);
  for (int i = 0; i < 1500; i++) {
    float u = pid.update(4.0f * (0 - angle), rate, 0.004f);
    rate += (u * 12.0f - rate * 1.0f) * 0.004f;
    angle += rate * 0.004f;
    if (i > 1000) worst = std::fmax(worst, std::fabs(angle));
  }
  assert(worst < 1.0f);
  puts("flight control: all tests passed");
}
