// Smart motion light: IR or PIR sensor, only at night, with a countdown digit.
#include "config.h"
#include "light_logic.h"

MotionLight lamp;
const uint8_t SEGMENTS[7] = {PIN_SEG_A, PIN_SEG_B, PIN_SEG_C, PIN_SEG_D, PIN_SEG_E, PIN_SEG_F, PIN_SEG_G};
const uint8_t DIGITS[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};  // bit 0 = a

void show(int digit) {
  for (uint8_t i = 0; i < 7; i++) digitalWrite(SEGMENTS[i], (DIGITS[digit] >> i) & 1);
}

void setup() {
  digitalWrite(PIN_RELAY, HIGH);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_IR, INPUT_PULLUP);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_BUZZ, OUTPUT);
  for (uint8_t p : SEGMENTS) pinMode(p, OUTPUT);
}

void loop() {
  bool wasOn = lamp.on;
  bool motion = digitalRead(PIN_IR) == LOW || digitalRead(PIN_PIR) == HIGH;
  bool dark = analogRead(PIN_LDR) < DARK_BELOW;
  digitalWrite(PIN_RELAY, lamp.update(motion, dark, millis(), HOLD_MS) ? LOW : HIGH);
  if (lamp.on && !wasOn) { digitalWrite(PIN_BUZZ, HIGH); delay(60); digitalWrite(PIN_BUZZ, LOW); }
  show(lamp.digit(millis(), HOLD_MS));
  delay(20);
}
