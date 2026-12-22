// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include "../firmware/exoskeleton/exo_control.h"
int main() {
  NEAR(muscleActivity(1500, 500, 2500), 0.5, 0.001);
  assert(muscleActivity(3000, 500, 520) == 0);       // not calibrated: no assistance
  float a = 0;
  for (int i = 0; i < 1000; i++) a = complementary(a, 0, 45, 0.01f);
  NEAR(a, 45, 0.1);

  // The motion must not advance while the wearer is relaxed.
  SitToStand m;
  m.syncTo({93, 90}); assert(m.phase == 0);
  for (int i = 0; i < 100; i++) m.update(0.0f, {93, 90}, 0.3f, 0.18f, 6);
  assert(m.phase == 0 && !m.pushing());

  // Simulated stand-up: joint speed proportional to duty.
  JointAngles j = {93, 90};
  JointPid hip, knee; hip.reset(j.hip); knee.reset(j.knee);
  int steps = 0, last = 0;
  while ((j.hip > 3 || j.knee > 3) && steps < 4000) {
    m.update(0.8f, j, 0.3f, 0.18f, 6);
    assert(m.phase == last || m.phase == last + 1); last = m.phase;
    float uh = hip.update(m.target().hip, j.hip, 0.01f, 0.020f, 0.004f, 0.0015f, 0.28f);
    float uk = knee.update(m.target().knee, j.knee, 0.01f, 0.020f, 0.004f, 0.0015f, 0.28f);
    assert(std::fabs(uh) <= 0.2801f && std::fabs(uk) <= 0.2801f);
    j.hip -= uh * 90 * 0.01f; j.knee -= uk * 90 * 0.01f;
    steps++;
  }
  assert(m.phase == 3 && steps < 4000);
  m.syncTo({50, 50}); assert(m.phase == 1);
  m.syncTo({0, 0});   assert(m.phase == 3);
  printf("exoskeleton: all tests passed (simulated stand-up %.1f s)\n", steps * 0.01);
}
