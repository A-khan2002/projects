// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/pf_controller/power_factor.h"
int main() {
  NEAR(phaseAngle(5000, 50), PF_PI / 2, 0.001);
  NEAR(phaseAngle(19000, 50), -2 * PF_PI * 0.05, 0.001);
  const float caps[3] = {47, 100, 220};
  float vi = 12.0f * 0.8f, pf = 0.7f, p = vi * pf, q = vi * std::sin(std::acos(pf));
  CapChoice c = chooseCapacitors(p, q, 0, caps, 12, 50);
  assert(c.mask != 0 && c.pf > 0.95f);
  float q2 = q;                                       // after switching the choice must stay the same
  for (int i = 0; i < 3; i++) if (c.mask & (1 << i)) q2 -= capacitorVar(caps[i], 12, 50);
  assert(chooseCapacitors(p, q2, c.mask, caps, 12, 50).mask == c.mask);
  assert(chooseCapacitors(10, 0, 0, caps, 12, 50).mask == 0);   // resistive load
  printf("power factor: all tests passed (0.70 -> %.2f)\n", c.pf);
}
