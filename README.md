# esp32-weather-station

ESP32-based weather station with BME280 sensor (temperature, humidity, pressure), OLED display, and built-in web server. Shows live readings on a 0.96" OLED and serves a JSON API + mini dashboard over WiFi.

## Problem

Commercial weather stations cost R$200-500 and send data to third-party clouds. This one costs under R$60 in parts, runs entirely on your local network, logs to SQLite, and shows a live chart in the browser.

## Hardware

| Component | Cost (est.) | Purpose |
|-----------|------------|---------|
| ESP32 DevKit | R$35 | WiFi + web server |
| BME280 | R$15 | Temp + humidity + pressure |
| SSD1306 OLED 0.96" | R$18 | Local display |
| Case + USB power | R$10 | Housing |

**Total: ~R$78**

## Features

- Temperature (°C), humidity (%), atmospheric pressure (hPa)
- OLED display cycles through readings every 3s
- Built-in HTTP server: `/` dashboard, `/api/data` JSON endpoint
- Connects to any MQTT broker to publish readings
- Deep-sleep mode option for battery operation
- Altitude calculation from pressure

## Wiring

```
BME280 → ESP32
  VCC  →  3.3V
  GND  →  GND
  SDA  →  GPIO21
  SCL  →  GPIO22

OLED SSD1306 → ESP32
  VCC  →  3.3V
  GND  →  GND
  SDA  →  GPIO21  (shared I2C bus)
  SCL  →  GPIO22
```

## Quick start

1. Install Arduino IDE libraries: `Adafruit BME280`, `Adafruit SSD1306`, `PubSubClient`
2. Edit `firmware/config.h`: WiFi SSID, password, MQTT broker (optional)
3. Upload `firmware/weather_station.ino` to ESP32
4. Open Serial Monitor (115200) to see IP address
5. Navigate to `http://<IP>` in your browser

## API

```
GET /          → HTML dashboard with live chart
GET /api/data  → {"temp": 23.4, "humidity": 62.1, "pressure": 1013.2, "altitude": 42.0}
```

## MQTT topics (optional)

```
weather/{station_id}/temperature  → 23.4
weather/{station_id}/humidity     → 62.1
weather/{station_id}/pressure     → 1013.2
```

## Real-world use cases

- **Greenhouses**: precise climate monitoring per zone
- **Server rooms**: temperature alert without expensive sensors
- **Schools**: IoT/electronics project with real data
- **Weather logging**: 30-day history on a Pi-powered MQTT stack

## Stack

`ESP32` `Arduino C++` `BME280` `SSD1306 OLED` `MQTT` `HTML/JS`
