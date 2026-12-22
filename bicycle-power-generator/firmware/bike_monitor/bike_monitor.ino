// Bicycle power generator: voltage, current, power, energy, rpm + battery protection
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "energy.h"

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
Hysteresis charge = {CHARGE_STOP, CHARGE_RESUME, true};
Hysteresis load = {LOAD_STOP, LOAD_RESUME, false};
float zeroAdc = 512, wattHours = 0;
volatile unsigned long lastEdge = 0, wheelPeriod = 0;

void onMagnet() {
  unsigned long now = micros();
  unsigned long gap = now - lastEdge;
  if (gap < 50000UL) return;             // ignore bounce (faster than 1200 rpm)
  wheelPeriod = gap;
  lastEdge = now;
}

float averageAdc(uint8_t pin) {
  long sum = 0;
  for (uint8_t i = 0; i < 64; i++) sum += analogRead(pin);
  return sum / 64.0f;
}

void setRelay(uint8_t pin, bool on) { digitalWrite(pin, on ? LOW : HIGH); }

void setup() {
  digitalWrite(PIN_RELAY, HIGH);         // set level before enabling output: relays stay off
  digitalWrite(PIN_LOAD, HIGH);
  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LOAD, OUTPUT);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_HALL, INPUT_PULLUP);
  Serial.begin(9600);
  Serial.println(F("seconds,volts,amps,watts,wh,rpm,kmh"));
  lcd.init();
  lcd.backlight();
  lcd.print(F("Bike Generator"));
  delay(500);
  zeroAdc = averageAdc(PIN_AMP);         // both relays are open, so current is zero here
  attachInterrupt(digitalPinToInterrupt(PIN_HALL), onMagnet, FALLING);
}

void loop() {
  static unsigned long last = millis();
  if (millis() - last < 500) return;
  float hours = (millis() - last) / 3600000.0f;
  last = millis();

  noInterrupts();
  unsigned long period = wheelPeriod, edge = lastEdge;
  interrupts();
  if (micros() - edge > 2000000UL) period = 0;   // no magnet for 2 s: wheel stopped

  float volts = dividerVolts(averageAdc(PIN_VOLT), ADC_REF, DIVIDER);
  float amps = hallAmps(averageAdc(PIN_AMP), zeroAdc, ADC_REF, AMP_MV);
  if (fabs(amps) < 0.1f) amps = 0;
  float watts = volts * amps;
  if (watts > 0) wattHours += watts * hours;
  float rpm = wheelRpm(period);
  float kmh = roadSpeedKmh(rpm, WHEEL_CIRCUMFERENCE_M);

  bool charging = charge.update(volts);
  setRelay(PIN_RELAY, charging);
  setRelay(PIN_LOAD, load.update(volts));
  digitalWrite(PIN_BUZZ, !charging);

  char a[7], b[7], c[7], line[17];
  dtostrf(volts, 4, 1, a); dtostrf(amps, 4, 1, b); dtostrf(watts, 3, 0, c);
  snprintf(line, sizeof line, "%sV%sA%sW  ", a, b, c);
  lcd.setCursor(0, 0); lcd.print(line);
  dtostrf(wattHours, 5, 1, a); dtostrf(kmh, 4, 1, b);
  snprintf(line, sizeof line, "%sWh %skm ", a, b);
  lcd.setCursor(0, 1); lcd.print(line);

  const float row[] = {millis() / 1000.0f, volts, amps, watts, wattHours, rpm, kmh};
  for (uint8_t i = 0; i < 7; i++) { Serial.print(row[i], 2); Serial.print(i < 6 ? ',' : '\n'); }
}
