// 4-channel nRF24L01 transmitter - Arduino Nano + two thumb joysticks
#include <SPI.h>
#include <RF24.h>
#include "config.h"
#include "packet.h"

RF24 radio(PIN_CE, PIN_CSN);
int centreYaw, centrePitch, centreRoll;
bool armReleased = false;  // the ARM switch must be seen OFF once after power-up

int averageRead(uint8_t pin) {
  long sum = 0;
  for (uint8_t i = 0; i < 32; i++) { sum += analogRead(pin); delay(2); }
  return sum / 32;
}

// Raw 0..1023 around a measured centre -> -500..500
int centredAxis(uint8_t pin, int centre, bool reverse) {
  int raw = analogRead(pin) - centre;
  if (abs(raw) <= DEAD_BAND) return 0;
  long out = raw > 0 ? 500L * (raw - DEAD_BAND) / (1023 - centre - DEAD_BAND)
                     : 500L * (raw + DEAD_BAND) / (centre - DEAD_BAND);
  out = constrain(out, -500L, 500L);
  return reverse ? -out : out;
}

// Spring-centred joystick: only the upper half is throttle, so releasing the stick cuts power.
int throttleAxis() {
  int raw = analogRead(PIN_THROTTLE);
  if (REVERSE_THROTTLE) raw = 1023 - raw;
  return constrain(map(raw, 540, 1010, 0, 1000), 0, 1000);
}

void setup() {
  pinMode(PIN_ARM, INPUT_PULLUP);
  pinMode(PIN_AUX, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);

  centreYaw = averageRead(PIN_YAW);      // do not touch the sticks while powering up
  centrePitch = averageRead(PIN_PITCH);
  centreRoll = averageRead(PIN_ROLL);

  if (!radio.begin()) {                  // wiring or 3.3 V problem -> fast blink forever
    while (true) { digitalWrite(PIN_LED, !digitalRead(PIN_LED)); delay(100); }
  }
  radio.setChannel(RADIO_CHANNEL);
  radio.setDataRate(RF24_250KBPS);       // slowest rate = longest range
  radio.setPALevel(RF24_PA_HIGH);
  radio.setPayloadSize(sizeof(ControlPacket));
  radio.setRetries(3, 2);
  radio.openWritingPipe(RADIO_ADDRESS);
  radio.stopListening();
}

void loop() {
  static unsigned long next = 0;
  if ((long)(millis() - next) < 0) return;
  next = millis() + 20;                  // 50 packets per second

  bool armSwitch = digitalRead(PIN_ARM) == LOW;
  if (!armSwitch) armReleased = true;

  ControlPacket p;
  p.throttle = throttleAxis();
  p.yaw   = centredAxis(PIN_YAW, centreYaw, REVERSE_YAW);
  p.pitch = centredAxis(PIN_PITCH, centrePitch, REVERSE_PITCH);
  p.roll  = centredAxis(PIN_ROLL, centreRoll, REVERSE_ROLL);
  p.armed = armSwitch && armReleased;
  p.aux   = digitalRead(PIN_AUX) == LOW;
  digitalWrite(PIN_LED, radio.write(&p, sizeof(p)));
}
