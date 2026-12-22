// 24 h -> "12:28 PM". Tested on a PC.
#pragma once
#include <stdint.h>

inline void timeText(uint8_t hour, uint8_t minute, bool colon, char out[9]) {
  uint8_t h = hour % 12;
  if (h == 0) h = 12;
  out[0] = h >= 10 ? '1' : ' ';
  out[1] = '0' + h % 10;
  out[2] = colon ? ':' : ' ';
  out[3] = '0' + minute / 10;
  out[4] = '0' + minute % 10;
  out[5] = ' ';
  out[6] = hour < 12 ? 'A' : 'P';
  out[7] = 'M';
  out[8] = 0;
}
