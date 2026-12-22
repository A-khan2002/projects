// PC test: g++ -std=c++17 tests/test_logic.cpp -o test_logic && ./test_logic
#include <cassert>
#include <cmath>
#include <cstdio>
#define NEAR(a, b, tol) assert(std::fabs((a) - (b)) <= (tol))

#include <cstring>
#include "../firmware/matrix_clock/time_text.h"
int main() {
  char t[9];
  timeText(12, 28, true, t);  assert(!strcmp(t, "12:28 PM"));
  timeText(0, 5, true, t);    assert(!strcmp(t, "12:05 AM"));
  timeText(9, 0, false, t);   assert(!strcmp(t, " 9 00 AM"));
  timeText(23, 59, true, t);  assert(!strcmp(t, "11:59 PM"));
  puts("clock: all tests passed");
}
