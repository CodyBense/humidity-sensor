#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <ArduinoJson.h>
#include "ClosedCube_HDC1080.h"

const char WIFI_SSID[] = "APT-10-307";
const char WIFI_PASSWORD[] = "eggsborn70";

String HOST_NAME = "192.168.1.245:8001";
String PATH_NAME = "/api/env";
String serverName = "http://192.168.1.247:8001/api/env";

unsigned long lastTime = 0;
unsigned long timerDelay = 3600000;

ClosedCube_HDC1080 hdc1080;

void setup() {
  Wire.begin();
  Serial.begin(9600);

  hdc1080.begin(0x40);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(".");
  }

  Serial.println("");
  Serial.print("Connected to WiFi with IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if ((millis() - lastTime) > timerDelay) {
    if (WiFi.status() == WL_CONNECTED) {
      WiFiClient client;
      HTTPClient http;

      float temp = hdc1080.readTemperature();
      float humidity = hdc1080.readHumidity();

      http.begin(serverName.c_str());

      http.addHeader("Content-Type", "application/json");

      JsonDocument doc;
      doc["temperature"] = (temp * 1.8) + 32;
      doc["humidity"] = humidity;

      String body;
      serializeJson(doc, body);
      int httpResponseCody = http.POST(body);

      http.end();
    } else {
      Serial.println("WiFi Disconnect");
    }
    lastTime = millis();
  }
}
