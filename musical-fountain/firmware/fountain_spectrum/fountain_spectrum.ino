// Musical fountain v2: bass, middle and treble each drive their own jet and colour.
#include "config.h"
#include "spectrum.h"

int16_t samples[SAMPLES];
BandLevel bands[3];
const float TONES[3][2] = {{80, 160}, {400, 800}, {1800, 3000}};  // Hz
const uint8_t PUMPS[3] = {PIN_BASS, PIN_MID, PIN_TREBLE};
const uint8_t LIGHTS[3] = {PIN_LED_R, PIN_LED_G, PIN_LED_B};

void record() {
  long sum = 0;
  uint32_t next = micros();
  for (uint8_t i = 0; i < SAMPLES; i++) {
    while ((int32_t)(micros() - next) < 0) {}
    next += SAMPLE_US;
    samples[i] = analogRead(PIN_SOUND);
    sum += samples[i];
  }
  int16_t mean = sum / SAMPLES;
  for (int16_t &s : samples) s -= mean;             // remove the microphone DC offset
}

void setup() {
  for (uint8_t i = 0; i < 3; i++) { pinMode(PUMPS[i], OUTPUT); pinMode(LIGHTS[i], OUTPUT); }
}

void loop() {
  record();
  for (uint8_t b = 0; b < 3; b++) {
    float a = toneLevel(samples, SAMPLES, TONES[b][0], 1e6f / SAMPLE_US);
    float c = toneLevel(samples, SAMPLES, TONES[b][1], 1e6f / SAMPLE_US);
    float v = bands[b].update(a > c ? a : c, SILENCE);
    analogWrite(PUMPS[b], v > 0.1f ? PUMP_MIN_PWM + (255 - PUMP_MIN_PWM) * v : 0);
    analogWrite(LIGHTS[b], 255 * v * v);            // squared: looks smoother to the eye
  }
}
