#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_BME280.h>
#include <Adafruit_SSD1306.h>
#include <PubSubClient.h>
#include "config.h"

Adafruit_BME280 bme;
Adafruit_SSD1306 display(128, 64, &Wire, -1);
WebServer server(80);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

float temp, hum, pres, alt;

void readSensors() {
  temp = bme.readTemperature();
  hum  = bme.readHumidity();
  pres = bme.readPressure() / 100.0F;
  alt  = bme.readAltitude(1013.25);
}

void updateDisplay(int page) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  if (page == 0) {
    display.setTextSize(2);
    display.println("Temp");
    display.setTextSize(3);
    display.print(temp, 1); display.println("C");
  } else if (page == 1) {
    display.setTextSize(2);
    display.println("Hum");
    display.setTextSize(3);
    display.print(hum, 1); display.println("%");
  } else {
    display.setTextSize(2);
    display.println("Press");
    display.setTextSize(2);
    display.print(pres, 0); display.println("hPa");
  }
  display.display();
}

void handleRoot() {
  String html = R"(<!DOCTYPE html><html><head><meta charset=UTF-8>
<meta http-equiv=refresh content=10>
<title>Weather Station</title>
<style>body{background:#0d1117;color:#c9d1d9;font-family:monospace;padding:2rem}
.val{color:#39d353;font-size:2rem}</style></head><body>
<h2>Weather Station</h2>)";
  html += "<p>Temp: <span class=val>" + String(temp,1) + "</span> °C</p>";
  html += "<p>Humidity: <span class=val>" + String(hum,1) + "</span> %</p>";
  html += "<p>Pressure: <span class=val>" + String(pres,0) + "</span> hPa</p>";
  html += "<p>Altitude: <span class=val>" + String(alt,0) + "</span> m</p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleAPI() {
  String json = "{\"temp\":" + String(temp,1) +
                ",\"humidity\":" + String(hum,1) +
                ",\"pressure\":" + String(pres,1) +
                ",\"altitude\":" + String(alt,1) + "}";
  server.send(200, "application/json", json);
}

void publishMQTT() {
  if (strlen(MQTT_BROKER) == 0) return;
  if (!mqtt.connected()) {
    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt.connect(STATION_ID);
  }
  String base = String("weather/") + STATION_ID + "/";
  mqtt.publish((base + "temperature").c_str(), String(temp,1).c_str());
  mqtt.publish((base + "humidity").c_str(),    String(hum,1).c_str());
  mqtt.publish((base + "pressure").c_str(),    String(pres,1).c_str());
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  bme.begin(BME_ADDR);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay(); display.display();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println("IP: " + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/api/data", handleAPI);
  server.begin();
}

unsigned long lastRead = 0;
int page = 0;

void loop() {
  server.handleClient();
  mqtt.loop();
  if (millis() - lastRead > INTERVAL_MS) {
    readSensors();
    publishMQTT();
    lastRead = millis();
  }
  updateDisplay(page++ % 3);
  delay(3000);
}
