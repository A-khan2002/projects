// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/receiver_plane/mixer.h"
int main() {
  Surfaces s = mixElevons(200, 0);    assert(s.left == 200 && s.right == 200);     // nose up
  s = mixElevons(0, 200);             assert(s.left == -200 && s.right == 200);    // roll right
  s = mixElevons(500, 500);           assert(s.left == 0 && s.right == 500);
  assert(surfacePulse(0, false, 0, 350) == 1500);
  assert(surfacePulse(500, false, 0, 350) == 1850);
  assert(surfacePulse(500, true, 0, 350) == 1150);
  assert(surfacePulse(9999, false, 20, 350) == 1870);
  puts("mixer: all tests passed");
}
