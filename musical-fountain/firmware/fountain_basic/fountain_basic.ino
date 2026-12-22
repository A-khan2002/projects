// Musical fountain v1: the pump jumps on every beat, LEDs alternate.
#include "config.h"

float average = 0;
bool pumpOn = false, redNext = true;
unsigned long changed = 0;

int loudness() {                         // peak-to-peak level over 25 ms
  int low = 1023, high = 0;
  unsigned long start = millis();
  while (millis() - start < 25) {
    int v = analogRead(PIN_SOUND);
    if (v < low) low = v;
    if (v > high) high = v;
  }
  return high - low;
}

void setPump(bool on) {
  if (on == pumpOn) return;
  if (millis() - changed < (pumpOn ? PUMP_MIN_ON : PUMP_MIN_OFF)) return;
  pumpOn = on;
  changed = millis();
  digitalWrite(PIN_PUMP, on ? LOW : HIGH);
  digitalWrite(PIN_RED, on && redNext);
  digitalWrite(PIN_BLUE, on && !redNext);
  if (on) redNext = !redNext;
}

void setup() {
  digitalWrite(PIN_PUMP, HIGH);          // relay off before the pin becomes an output
  pinMode(PIN_PUMP, OUTPUT);
  pinMode(PIN_RED, OUTPUT);
  pinMode(PIN_BLUE, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int level = loudness();
  average += (level - average) * 0.05f;  // slowly follows the volume of the song
  setPump(level > NOISE_FLOOR && level > average * SENSITIVITY);
  Serial.print(level); Serial.print(' '); Serial.println(average);  // open Serial Plotter
}
