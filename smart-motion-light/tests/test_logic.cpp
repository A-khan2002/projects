// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/motion_light/light_logic.h"
int main() {
  MotionLight l;
  assert(!l.update(true, false, 0, 30000));           // daytime
  assert(l.update(true, true, 1000, 30000));
  assert(l.digit(1000, 30000) == 9);
  assert(l.update(false, false, 20000, 30000));       // own light must not switch it off
  assert(l.update(true, false, 25000, 30000));        // new motion restarts the time
  assert(l.update(false, false, 54999, 30000));
  assert(l.digit(54999, 30000) == 1);
  assert(!l.update(false, false, 55000, 30000));
  assert(l.digit(55000, 30000) == 0);
  puts("motion light: all tests passed");
}
