#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include "DHT.h"

const char* DB = "https://krishi-salahe-default-rtdb.asia-southeast1.firebasedatabase.app"; // no slash at end

#define MOIST_PIN 34
#define DHT_PIN 15
#define RELAY_PIN 26

DHT dht(DHT_PIN, DHT22);

struct Crop { const char* name; int low; int high; };
Crop crops[] = {
  {"Tur", 30, 50},
  {"Jowar", 25, 45},
  {"Chickpea", 25, 40},
  {"Sugarcane", 50, 75},
  {"Soybean", 35, 55},
  {"Green Gram", 30, 48},
  {"Sunflower", 30, 50},
  {"Maize", 40, 65},
  {"Ragi", 30, 55},
  {"Paddy", 60, 85}
};
const int NUM_CROPS = sizeof(crops) / sizeof(crops[0]);
int cropIndex = 0;
bool pumpOn = false;

void sendData(int moisture, float temp, float hum, Crop c) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, String(DB) + "/field1.json");
  http.addHeader("Content-Type", "application/json");
  String body = "{\"moisture\":" + String(moisture) +
                ",\"temp\":" + String(temp, 1) +
                ",\"humidity\":" + String(hum, 1) +
                ",\"pump\":" + (pumpOn ? "true" : "false") +
                ",\"crop\":\"" + c.name + "\"}";
  int code = http.PUT(body);
  if (code <= 0 || code >= 400) Serial.printf("Firebase PUT error: %d\n", code);
  http.end();
}

void readCrop() {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  http.begin(client, String(DB) + "/control/cropIndex.json");
  if (http.GET() == 200) {
    String s = http.getString();
    s.trim();
    if (s.length() > 0 && isDigit(s[0])) {
      int i = s.toInt();
      if (i >= 0 && i < NUM_CROPS) cropIndex = i;
    }
  }
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  dht.begin();
  WiFi.begin("Wokwi-GUEST", "", 6);
}

unsigned long loopCount = 0;

void loop() {
  int moisture = map(analogRead(MOIST_PIN), 0, 4095, 0, 100);
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  if (isnan(temp)) temp = 0;
  if (isnan(hum)) hum = 0;

  bool online = (WiFi.status() == WL_CONNECTED);
  if (online && (loopCount % 3 == 0)) readCrop();
  loopCount++;
  Crop c = crops[cropIndex];

  // Core logic: works even with no internet
  if (moisture < c.low) pumpOn = true;
  else if (moisture > c.high) pumpOn = false;
  digitalWrite(RELAY_PIN, pumpOn ? HIGH : LOW);

  if (online) sendData(moisture, temp, hum, c);

  Serial.printf("%s | %d%% | %.1fC | %.1f%%RH | Pump %s | %s\n", c.name, moisture,
                temp, hum, pumpOn ? "ON" : "OFF", online ? "online" : "offline");
  delay(1500);
}
