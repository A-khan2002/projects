// EMG-triggered sit-to-stand assistance - NUCLEO-F103RB, 4 worm-gear motors, 4 x IBT-2
// Bench-test with the frame EMPTY first. Read docs/SAFETY.md before anyone wears it.
#include <Wire.h>
#include "config.h"
#include "exo_control.h"

struct Imu { uint8_t address; float bias; float angle; float rate; };
Imu thigh = {IMU_THIGH, 0, 0, 0}, shank = {IMU_SHANK, 0, 0, 0};
SitToStand motion;
JointPid hipPid, kneePid;
float emgRest = 0, emgMax = 0, emgSmooth = 0;
bool fault = false;
const char *faultText = "";

const uint32_t MOTOR_PINS[4][2] = {{PIN_LHIP_R, PIN_LHIP_L}, {PIN_RHIP_R, PIN_RHIP_L},
                                   {PIN_LKNEE_R, PIN_LKNEE_L}, {PIN_RKNEE_R, PIN_RKNEE_L}};

void setMotor(uint8_t i, float duty) {            // +1 extend .. -1 flex
  int pwm = (int)(fabsf(duty) * PWM_FULL);
  analogWrite(MOTOR_PINS[i][0], duty > 0 ? pwm : 0);
  analogWrite(MOTOR_PINS[i][1], duty < 0 ? pwm : 0);
}

void motorsOff() { for (uint8_t i = 0; i < 4; i++) setMotor(i, 0); }

// The worm gears lock by themselves, so cutting power holds the posture.
void trip(const char *why) {
  motorsOff();
  digitalWrite(PIN_ENABLE, LOW);
  if (!fault) { Serial.print("FAULT: "); Serial.println(why); }
  fault = true;
  faultText = why;
}

void imuWrite(uint8_t address, uint8_t reg, uint8_t value) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

bool imuBytes(uint8_t address, uint8_t reg, uint8_t *out, uint8_t n) {
  Wire.beginTransmission(address);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(address, n) != n) return false;
  while (n--) *out++ = Wire.read();
  return true;
}

bool imuBegin(Imu &m) {
  uint8_t id = 0;
  if (!imuBytes(m.address, 0x0F, &id, 1) || id != 0x68) return false;  // WHO_AM_I
  imuWrite(m.address, 0x10, 0x60);                // gyro 119 Hz, 245 deg/s
  imuWrite(m.address, 0x20, 0x60);                // accelerometer 119 Hz, 2 g
  return true;
}

// Segment angle from vertical. Mount both IMUs with X down the limb and Z to the outside.
bool imuRead(Imu &m, float dt, bool first) {
  uint8_t g[6], a[6];
  if (!imuBytes(m.address, 0x18, g, 6) || !imuBytes(m.address, 0x28, a, 6)) return false;
  float ax = (int16_t)(a[1] << 8 | a[0]), ay = (int16_t)(a[3] << 8 | a[2]);
  float acc = atan2f(ay, -ax) * RAD_TO_DEG;
  m.rate = GYRO_SIGN * (int16_t)(g[5] << 8 | g[4]) * 0.00875f - m.bias;
  m.angle = first ? acc : complementary(m.angle, m.rate, acc, dt);
  return true;
}

JointAngles joints() {                            // torso is assumed vertical
  return {fabsf(thigh.angle), fabsf(thigh.angle - shank.angle)};
}

float readEmg() {
  float raw = max(analogRead(PIN_EMG_QUAD), analogRead(PIN_EMG_HAM));
  emgSmooth += (raw - emgSmooth) * 0.15f;         // about 10 Hz envelope
  return emgSmooth;
}

float averageEmg(unsigned long ms) {
  double sum = 0;
  unsigned long n = 0, start = millis();
  while (millis() - start < ms) { sum += readEmg(); n++; delay(5); }
  return sum / n;
}

bool estopPressed() { return digitalRead(PIN_ESTOP) == HIGH; }  // broken wire = pressed

void setup() {
  pinMode(PIN_ENABLE, OUTPUT);
  digitalWrite(PIN_ENABLE, LOW);
  pinMode(PIN_STATUS, OUTPUT);
  pinMode(PIN_ESTOP, INPUT_PULLUP);
  pinMode(PIN_SIT, INPUT_PULLUP);
  analogReadResolution(12);
  analogWriteResolution(10);
  analogWriteFrequency(15000);
  motorsOff();
  Serial.begin(115200);
  Wire.setSCL(PB8);
  Wire.setSDA(PB9);
  Wire.begin();
  Wire.setClock(400000);

  if (!imuBegin(thigh) || !imuBegin(shank)) { trip("IMU not found"); return; }

  Serial.println("Sit still and relax...");
  float bt = 0, bs = 0;
  for (int i = 0; i < 200; i++) {
    if (!imuRead(thigh, LOOP_DT, true) || !imuRead(shank, LOOP_DT, true)) { trip("IMU read"); return; }
    bt += thigh.rate; bs += shank.rate;
    delay(10);
  }
  thigh.bias = bt / 200;
  shank.bias = bs / 200;
  emgRest = averageEmg(2000);
  Serial.println("Tighten the thigh muscle hard...");
  delay(1000);
  emgMax = averageEmg(2000);
  if (emgMax - emgRest < 50) { trip("EMG calibration"); return; }

  JointAngles j = joints();
  motion.syncTo(j);
  hipPid.reset(j.hip);
  kneePid.reset(j.knee);
  if (estopPressed()) { trip("E-stop"); return; }
  digitalWrite(PIN_ENABLE, HIGH);
  Serial.println("phase,activity,hip,knee,hip_duty,knee_duty");
}

void loop() {
  static unsigned long next = micros();
  if ((long)(micros() - next) < 0) return;
  next = micros() + (unsigned long)(LOOP_DT * 1e6f);

  if (estopPressed()) trip("E-stop");
  if (fault) {                                    // latched: power-cycle to restart
    digitalWrite(PIN_STATUS, (millis() / 150) % 2);
    return;
  }
  if (!imuRead(thigh, LOOP_DT, false) || !imuRead(shank, LOOP_DT, false)) { trip("IMU lost"); return; }
  if (fabsf(thigh.rate) > MAX_JOINT_RATE || fabsf(shank.rate) > MAX_JOINT_RATE) { trip("Too fast"); return; }

  JointAngles j = joints();
  float activity = muscleActivity(readEmg(), emgRest, emgMax);
  motion.update(activity, j, EMG_ON, EMG_OFF, PHASE_TOLERANCE);

  float hip = 0, knee = 0;
  if (digitalRead(PIN_SIT) == LOW) {              // sit down only while the button is held
    if (j.hip < PHASES[0].hip) hip = -SIT_DUTY;
    if (j.knee < PHASES[0].knee) knee = -SIT_DUTY;
    motion.syncTo(j);
    hipPid.reset(j.hip);
    kneePid.reset(j.knee);
  } else if (motion.pushing()) {
    float limit = DUTY_LIMIT * activity;          // proportional assistance
    JointAngles t = motion.target();
    hip = hipPid.update(t.hip, j.hip, LOOP_DT, KP, KI, KD, limit);
    knee = kneePid.update(t.knee, j.knee, LOOP_DT, KP, KI, KD, limit);
  } else {                                        // relaxed: worm gears hold the pose
    hipPid.reset(j.hip);
    kneePid.reset(j.knee);
  }
  setMotor(0, hip); setMotor(1, hip); setMotor(2, knee); setMotor(3, knee);
  digitalWrite(PIN_STATUS, motion.pushing());

  static uint8_t tick = 0;
  if (++tick >= 10) {
    tick = 0;
    const float row[] = {activity, j.hip, j.knee, hip, knee};
    Serial.print(motion.phase);
    for (float v : row) { Serial.print(','); Serial.print(v, 2); }
    Serial.println();
  }
}
