// Automatic power-factor improvement for a low-voltage transmission-line model.
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "power_factor.h"

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);
ESP8266WebServer server(80);
volatile uint32_t edgeV = 0;
volatile int32_t lagSum = 0;
volatile uint16_t lagCount = 0;
uint8_t connected = 0;
float amps = 0, pf = 1, phi = 0;

void IRAM_ATTR onVoltageEdge() { edgeV = micros(); }
void IRAM_ATTR onCurrentEdge() {
  int32_t d = micros() - edgeV;
  const int32_t period = 1000000L / 50;
  if (d < 0 || d > period + 1000) return;     // no valid voltage edge before it
  if (d > period / 2) d -= period;            // current leads
  lagSum += d;
  lagCount++;
}

void applyCapacitors(uint8_t mask) {
  digitalWrite(PIN_C1, mask & 1);
  digitalWrite(PIN_C2, (mask >> 1) & 1);
  digitalWrite(PIN_C3, !((mask >> 2) & 1));   // active LOW
  connected = mask;
}

float currentRms() {                          // 5 mains cycles, DC offset removed
  double sum = 0, squares = 0;
  uint32_t n = 0, start = millis();
  while (millis() - start < 100) {
    float x = analogRead(PIN_AMP);
    sum += x; squares += x * x; n++;
    delayMicroseconds(150);
  }
  double mean = sum / n;
  return sqrt(fmax(0.0, squares / n - mean * mean)) * AMPS_PER_COUNT;
}

void sendJson() {
  String s = "{\"device\":\"power_factor\",\"current\":" + String(amps, 3) +
             ",\"pf\":" + String(pf, 3) + ",\"angle\":" + String(phi * 57.2958f, 1) +
             ",\"capacitors\":" + String(connected) + "}";
  server.send(200, "application/json", s);
}

void setup() {
  digitalWrite(PIN_C3, HIGH);
  pinMode(PIN_C1, OUTPUT);
  pinMode(PIN_C2, OUTPUT);
  pinMode(PIN_C3, OUTPUT);
  applyCapacitors(0);
  pinMode(PIN_ZC_V, INPUT_PULLUP);
  pinMode(PIN_ZC_I, INPUT_PULLUP);
  Wire.begin();                               // SDA = D2, SCL = D1
  lcd.init();
  lcd.backlight();
  attachInterrupt(digitalPinToInterrupt(PIN_ZC_V), onVoltageEdge, RISING);
  attachInterrupt(digitalPinToInterrupt(PIN_ZC_I), onCurrentEdge, RISING);
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_NAME, AP_PASS);
  server.on("/data.json", sendJson);
  server.on("/", sendJson);
  server.begin();
}

void loop() {
  server.handleClient();
  static uint32_t last = 0;
  if (millis() - last < 1000) return;
  last = millis();

  noInterrupts();
  int32_t sum = lagSum; uint16_t count = lagCount;
  lagSum = 0; lagCount = 0;
  interrupts();
  amps = currentRms();

  if (count < 20 || amps < 0.05f) {           // no load: remove all capacitors
    applyCapacitors(0);
    pf = 1; phi = 0;
  } else {
    phi = phaseAngle(sum / (int32_t)count, LINE_HZ);
    pf = fabsf(cosf(phi));
    float s = V_RMS * amps;
    CapChoice c = chooseCapacitors(s * pf, s * sinf(phi), connected, CAP_UF, V_RMS, LINE_HZ);
    if (c.mask != connected && c.pf > pf + 0.02f) applyCapacitors(c.mask);
  }

  lcd.setCursor(0, 0);
  lcd.printf("PF %.2f %s    ", pf, phi >= 0 ? "lag" : "lead");
  lcd.setCursor(0, 1);
  lcd.printf("I %.2fA  C %c%c%c ", amps, connected & 1 ? '1' : '-', connected & 2 ? '2' : '-', connected & 4 ? '3' : '-');
}
