// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/bike_monitor/energy.h"
int main() {
  NEAR(dividerVolts(491, 5.0f, 5.0f), 12.0, 0.03);
  NEAR(hallAmps(512 + 102.3f, 512, 5.0f, 100), 5.0, 0.01);
  NEAR(wheelRpm(300000), 200, 0.01);
  assert(wheelRpm(0) == 0);
  NEAR(roadSpeedKmh(200, 2.10f), 25.2, 0.01);
  Hysteresis charge = {14.4f, 13.2f, true};
  assert(charge.update(14.0f)); assert(!charge.update(14.5f));
  assert(!charge.update(13.8f)); assert(charge.update(13.1f));
  Hysteresis load = {11.3f, 12.4f, false};
  assert(!load.update(12.0f)); assert(load.update(12.5f));
  assert(load.update(11.8f)); assert(!load.update(11.2f));
  puts("energy: all tests passed");
}
