// 64x16 LED wall clock - Arduino Uno, two P10 panels, DS3231 real-time clock
#include <SPI.h>
#include <Wire.h>
#include <DMD2.h>
#include <fonts/SystemFont5x7.h>
#include <RTClib.h>
#include "config.h"
#include "time_text.h"

SPIDMD panel(PANELS, 1, PIN_PANEL_OE, PIN_PANEL_A, PIN_PANEL_B, PIN_PANEL_LAT);
RTC_DS3231 rtc;
uint8_t editing = 0;                     // 0 = run, 1 = hour, 2 = minute

bool pressed(uint8_t pin) {              // true once per press
  static uint8_t state[2] = {HIGH, HIGH};
  static unsigned long when[2] = {0, 0};
  uint8_t i = pin == PIN_BUTTON_UP, now = digitalRead(pin);
  if (now != state[i] && millis() - when[i] > 40) {
    when[i] = millis();
    state[i] = now;
    return now == LOW;
  }
  return false;
}

void showCentred(const char *text) {     // each character is 6 pixels wide
  int x = (PANELS * 32 - (int)strlen(text) * 6) / 2;
  panel.drawString(x < 0 ? 0 : x, 4, text);
}

void setup() {
  pinMode(PIN_BUTTON_SET, INPUT_PULLUP);
  pinMode(PIN_BUTTON_UP, INPUT_PULLUP);
  panel.setBrightness(BRIGHTNESS);
  panel.selectFont(SystemFont5x7);
  panel.begin();
  if (!rtc.begin()) { showCentred("NO RTC"); while (true) {} }
  if (rtc.lostPower()) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  static char shown[12] = "";
  DateTime t = rtc.now();
  if (pressed(PIN_BUTTON_SET)) editing = (editing + 1) % 3;
  if (editing && pressed(PIN_BUTTON_UP)) {
    uint8_t h = t.hour(), m = t.minute();
    if (editing == 1) h = (h + 1) % 24; else m = (m + 1) % 60;
    rtc.adjust(DateTime(t.year(), t.month(), t.day(), h, m, 0));
    t = rtc.now();
  }
  char text[12];
  bool blink = millis() / 500 % 2;
  if (!editing && t.second() >= 55) {
    strncpy(text, MESSAGE, 10); text[10] = 0;
  } else {
    timeText(t.hour(), t.minute(), editing ? true : blink, text);
    if (editing == 1 && blink) text[0] = text[1] = ' ';
    if (editing == 2 && blink) text[3] = text[4] = ' ';
  }
  if (strcmp(text, shown) != 0) { strcpy(shown, text); panel.clearScreen(); showCentred(text); }
  delay(10);
}
