#pragma once

#define WIFI_SSID       "YourWiFi"
#define WIFI_PASS       "YourPassword"
#define STATION_ID      "station01"

// MQTT (leave empty to disable)
#define MQTT_BROKER     ""
#define MQTT_PORT       1883

// Deep sleep (0 = disabled)
#define SLEEP_SECONDS   0

// I2C pins
#define SDA_PIN         21
#define SCL_PIN         22

// BME280 I2C address (0x76 or 0x77)
#define BME_ADDR        0x76

// Publish interval (ms)
#define INTERVAL_MS     10000
