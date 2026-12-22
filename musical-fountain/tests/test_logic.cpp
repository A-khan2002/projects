// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/fountain_spectrum/spectrum.h"
int main() {
  int16_t x[128];
  auto tone = [&](float f) { for (int i = 0; i < 128; i++) x[i] = (int16_t)(200 * std::sin(2 * M_PI * f * i / 8000)); };
  tone(500);  NEAR(toneLevel(x, 128, 500, 8000), 200, 5);
  assert(toneLevel(x, 128, 3000, 8000) < 10);
  tone(3000); assert(toneLevel(x, 128, 3000, 8000) > 190);
  assert(toneLevel(x, 128, 80, 8000) < 10);
  BandLevel b;
  assert(b.update(0.5f, 1.5f) == 0);                 // silence
  NEAR(b.update(100, 1.5f), 1.0, 0.001);
  float fall = b.update(0, 1.5f); assert(fall < 1 && fall > 0.5f);
  puts("spectrum: all tests passed");
}
