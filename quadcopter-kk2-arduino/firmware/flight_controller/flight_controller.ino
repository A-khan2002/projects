// Self-levelling quad-X flight controller for learning - Arduino Nano.
// REMOVE THE PROPELLERS until every check in docs/SETUP.md has passed.
#include <Wire.h>
#include <SPI.h>
#include <RF24.h>
#include "config.h"
#include "packet.h"
#include "control.h"

constexpr uint8_t MPU = 0x68;
RF24 radio(PIN_CE, PIN_CSN);
ControlPacket cmd = {0, 0, 0, 0, 0, 0};
unsigned long lastPacket = 0;
bool linkSeen = false, armed = false, sensorOk = false;

Pid rollPid(KP_RP, KI_RP, KD_RP), pitchPid(KP_RP, KI_RP, KD_RP), yawPid(KP_Y, KI_Y, KD_Y);
float gyroBias[3] = {0, 0, 0};
float rateRoll, ratePitch, rateYaw, angleRoll = 0, anglePitch = 0;
uint32_t loopStart;

void mpuWrite(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

// Reads accelerometer + gyro. Mount the MPU6050 flat with its X arrow to the front.
bool mpuRead(int16_t acc[3], int16_t gyr[3]) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(MPU, (uint8_t)14) != 14) return false;
  int16_t raw[7];
  for (int16_t &r : raw) { uint8_t hi = Wire.read(); r = (hi << 8) | Wire.read(); }
  for (uint8_t i = 0; i < 3; i++) { acc[i] = raw[i]; gyr[i] = raw[i + 4]; }
  return true;
}

void pulseEscs(const uint16_t us[4]) {
  const uint8_t bits[4] = {1 << PIN_ESC1, 1 << PIN_ESC2, 1 << PIN_ESC3, 1 << PIN_ESC4};
  uint8_t pending = bits[0] | bits[1] | bits[2] | bits[3];
  PORTD |= pending;
  uint32_t start = micros();
  while (pending) {
    uint32_t t = micros() - start;
    for (uint8_t i = 0; i < 4; i++)
      if ((pending & bits[i]) && t >= us[i]) { PORTD &= ~bits[i]; pending &= ~bits[i]; }
  }
}

void motorsOff() {
  const uint16_t off[4] = {1000, 1000, 1000, 1000};
  pulseEscs(off);
}

void updateAttitude() {
  int16_t a[3], g[3];
  sensorOk = mpuRead(a, g);
  if (!sensorOk) return;
  constexpr float DT = LOOP_US * 1e-6f;
  // 65.5 LSB per deg/s at +/-500 deg/s. Axes converted to: right +, nose up +, clockwise +.
  rateRoll  =  (g[0] - gyroBias[0]) / 65.5f;
  ratePitch = -(g[1] - gyroBias[1]) / 65.5f;
  rateYaw   = -(g[2] - gyroBias[2]) / 65.5f;
  float ax = a[0], ay = a[1], az = a[2];
  float accRoll  = atan2(ay, az) * RAD_TO_DEG;
  float accPitch = atan2(ax, sqrt(ay * ay + az * az)) * RAD_TO_DEG;
  angleRoll  = 0.996f * (angleRoll + rateRoll * DT) + 0.004f * accRoll;
  anglePitch = 0.996f * (anglePitch + ratePitch * DT) + 0.004f * accPitch;
}

void updateRadio() {
  while (radio.available()) {
    radio.read(&cmd, sizeof(cmd));
    lastPacket = millis();
    linkSeen = true;
  }
  bool linkOk = linkSeen && millis() - lastPacket < LINK_TIMEOUT;
  if (!linkOk || !cmd.armed || !sensorOk) {
    armed = false;
  } else if (!armed && cmd.throttle < 20 && fabs(angleRoll) < 10 && fabs(anglePitch) < 10) {
    armed = true;                         // arm only with throttle down and the frame level
    rollPid.reset(rateRoll);
    pitchPid.reset(ratePitch);
    yawPid.reset(rateYaw);
  }
  if (fabs(angleRoll) > 70 || fabs(anglePitch) > 70) armed = false;  // crashed / flipped
}

void setup() {
  DDRD |= (1 << PIN_ESC1) | (1 << PIN_ESC2) | (1 << PIN_ESC3) | (1 << PIN_ESC4);
  pinMode(PIN_LED, OUTPUT);
  Wire.begin();
  Wire.setClock(400000);
  Wire.setWireTimeout(3000, true);        // a loose wire must not freeze the loop
  mpuWrite(0x6B, 0x01);                   // wake up, gyro clock
  mpuWrite(0x1A, 0x03);                   // 44 Hz low-pass
  mpuWrite(0x1B, 0x08);                   // gyro +/-500 deg/s
  mpuWrite(0x1C, 0x10);                   // accelerometer +/-8 g

  // Gyro calibration: keep the frame still. ESCs receive "off" pulses meanwhile.
  int32_t sum[3] = {0, 0, 0};
  int good = 0;
  for (int i = 0; i < 1000; i++) {
    int16_t a[3], g[3];
    if (mpuRead(a, g)) { for (uint8_t k = 0; k < 3; k++) sum[k] += g[k]; good++; }
    motorsOff();
    delay(2);
  }
  if (good < 900 || !radio.begin()) {     // hardware fault: never arm
    while (true) { motorsOff(); delay(3); }
  }
  for (uint8_t k = 0; k < 3; k++) gyroBias[k] = (float)sum[k] / good;

  radio.setChannel(RADIO_CHANNEL);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_HIGH);
  radio.setPayloadSize(sizeof(ControlPacket));
  radio.openReadingPipe(1, RADIO_ADDRESS);
  radio.startListening();
  loopStart = micros();
}

void loop() {
  updateAttitude();
  updateRadio();

  uint16_t out[4] = {1000, 1000, 1000, 1000};
  if (armed) {
    constexpr float DT = LOOP_US * 1e-6f;
    float wantRoll  = ANGLE_GAIN * (cmd.roll  / 500.0f * MAX_ANGLE - angleRoll);
    float wantPitch = ANGLE_GAIN * (cmd.pitch / 500.0f * MAX_ANGLE - anglePitch);
    float wantYaw   = cmd.yaw / 500.0f * MAX_YAW_RATE;
    float r = rollPid.update(wantRoll, rateRoll, DT);
    float p = pitchPid.update(wantPitch, ratePitch, DT);
    float y = yawPid.update(wantYaw, rateYaw, DT);
    if (cmd.throttle < 20) {              // on the ground: no integral wind-up
      rollPid.integral = pitchPid.integral = yawPid.integral = 0;
      r = p = y = 0;
    }
    float t = PULSE_IDLE + cmd.throttle * (float)(THROTTLE_CEILING - PULSE_IDLE) / 1000.0f;
    Motors m = mixQuadX(t, r, p, y, PULSE_IDLE, PULSE_MAX);
    for (uint8_t i = 0; i < 4; i++) out[i] = (uint16_t)m.m[i];
  }
  digitalWrite(PIN_LED, armed);

  while (micros() - loopStart < LOOP_US) {}
  loopStart = micros();
  pulseEscs(out);
}
