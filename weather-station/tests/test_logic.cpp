// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include <cstring>
#include "../firmware/weather_station/meteo.h"
int main() {
  NEAR(dewPoint(25, 60), 16.7, 0.2);
  NEAR(dewPoint(20, 100), 20, 0.01);
  NEAR(seaLevelPressure(1013.25f, 0), 1013.25, 0.01);
  NEAR(seaLevelPressure(974.3f, 330), 1013.3, 0.8);
  assert(!strcmp(outlook(-4), "storm possible") && !strcmp(outlook(0), "steady"));
  puts("weather: all tests passed");
}
