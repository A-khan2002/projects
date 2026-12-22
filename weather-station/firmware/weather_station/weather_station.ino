// Wi-Fi weather station - NodeMCU ESP8266, DHT22, BMP280, rain plate and LDR
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include "config.h"
#include "meteo.h"
#include "web_page.h"

ESP8266WebServer server(80);
DHT dht(PIN_DHT, DHT22);
Adafruit_BMP280 bmp;
bool bmpOk = false, rain = false;
float temperature = NAN, humidity = NAN, pressure = NAN;
int light = 0;
int16_t tempHistory[HISTORY], pressureHistory[HISTORY];   // value x 10
uint16_t points = 0;
const int16_t EMPTY = -32768;

String number(float v, uint8_t digits) { return isnan(v) ? String("null") : String(v, digits); }

float change3h() {                       // 36 points of 5 minutes
  if (points < 37) return 0;
  int16_t now = pressureHistory[points - 1], old = pressureHistory[points - 37];
  return (now == EMPTY || old == EMPTY) ? 0 : (now - old) / 10.0f;
}

void push(int16_t *store, float v) {
  int16_t x = isnan(v) ? EMPTY : (int16_t)lroundf(v * 10);
  if (points == HISTORY) {
    memmove(store, store + 1, (HISTORY - 1) * sizeof(int16_t));
    store[HISTORY - 1] = x;
  } else {
    store[points] = x;
  }
}

void sample() {
  humidity = dht.readHumidity();
  temperature = dht.readTemperature();
  pressure = bmpOk ? seaLevelPressure(bmp.readPressure() / 100.0f, ALTITUDE_M) : NAN;
  light = analogRead(PIN_LDR) * 100L / 1023;
  digitalWrite(PIN_RAIN_POWER, HIGH);    // short power pulses stop the plate corroding
  delay(20);
  rain = digitalRead(PIN_RAIN) == LOW;
  digitalWrite(PIN_RAIN_POWER, LOW);
}

void sendData() {
  String s = "{\"device\":\"weather\",\"temperature\":" + number(temperature, 1) +
             ",\"humidity\":" + number(humidity, 1) +
             ",\"dew_point\":" + number(dewPoint(temperature, humidity), 1) +
             ",\"pressure\":" + number(pressure, 1) + ",\"light\":" + String(light) +
             ",\"rain\":" + (rain ? "true" : "false") + ",\"outlook\":\"" + outlook(change3h()) + "\"}";
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", s);
}

void sendHistory() {
  String s = "[";
  s.reserve(points * 6 + 4);
  for (uint16_t i = 0; i < points; i++) {
    if (i) s += ',';
    if (tempHistory[i] == EMPTY) s += "null"; else s += String(tempHistory[i] / 10.0f, 1);
  }
  server.send(200, "application/json", s + "]");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_RAIN, INPUT);
  pinMode(PIN_RAIN_POWER, OUTPUT);
  dht.begin();
  bmpOk = bmp.begin(BMP_ADDRESS);
  if (!bmpOk) Serial.println("BMP280 not found: check wiring or try address 0x77");
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_NAME, WIFI_PASS);
  for (uint8_t i = 0; i < 40 && WiFi.status() != WL_CONNECTED; i++) { delay(500); Serial.print('.'); }
  Serial.print("\nOpen http://");
  Serial.println(WiFi.localIP());
  MDNS.begin("weather");                 // http://weather.local
  server.on("/", [] { server.send_P(200, "text/html", PAGE); });
  server.on("/data.json", sendData);
  server.on("/history.json", sendHistory);
  server.begin();
  delay(2000);                           // DHT22 needs time after power-up
  sample();
}

void loop() {
  server.handleClient();
  MDNS.update();
  static unsigned long lastSample = 0, lastPoint = 0;
  if (millis() - lastSample >= SAMPLE_MS) { lastSample = millis(); sample(); }
  if (points == 0 || millis() - lastPoint >= 300000UL) {
    lastPoint = millis();
    push(tempHistory, temperature);
    push(pressureHistory, pressure);
    if (points < HISTORY) points++;
  }
}
