# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

ESP32-based smart home system using the Arduino framework. Sensors (DHT22, PIR, LDR) push data to ThingSpeak Cloud over WiFi; relays are controlled remotely via ThingSpeak or an optional local web server. An on-device automation engine fires rules based on sensor thresholds.

## Toolchain

- **Arduino IDE** with ESP32 board support (`espressif/arduino-esp32`)
- Upload via USB or OTA (`ArduinoOTA`) once firmware is running
- No build system other than Arduino IDE — open `firmware/smarthome/smarthome.ino` to compile and flash

## File Layout

```
firmware/smarthome/
├── smarthome.ino      # Main sketch: setup(), loop(), WiFi reconnect
├── config.h           # WiFi credentials, ThingSpeak keys/channel, pin defs, thresholds — NOT committed
├── sensors.h/.cpp     # DHT22, PIR, LDR read functions
├── actuators.h/.cpp   # Relay control
├── thingspeak.h/.cpp  # HTTP GET to send/read ThingSpeak fields
├── automation.h/.cpp  # Rule engine (threshold → relay action)
└── webserver.h/.cpp   # Optional LAN-only HTTP server (/status, /relay/N/on|off)
```

## Pin Mapping

| Device | GPIO |
|---|---|
| DHT22 DATA | 4 |
| PIR OUT | 14 |
| LDR (ADC) | 34 |
| Relay 1 (Light) | 26 |
| Relay 2 (Fan) | 27 |
| Status LED | 2 (built-in) |

## config.h (must be created locally, never committed)

```cpp
#pragma once
#define WIFI_SSID         "your_ssid"
#define WIFI_PASSWORD     "your_password"
#define TS_WRITE_API_KEY  "your_write_key"
#define TS_READ_API_KEY   "your_read_key"
#define TS_CHANNEL_ID     123456
#define PIN_DHT           4
#define PIN_PIR           14
#define PIN_LDR           34
#define PIN_RELAY1        26
#define PIN_RELAY2        27
#define TEMP_THRESHOLD    35.0   // °C — turn fan on
#define LIGHT_THRESHOLD   20.0   // % — turn light on
#define SEND_INTERVAL_MS  15000  // 15 s between ThingSpeak updates
```

## ThingSpeak Channel Fields

| Field | Data | Notes |
|---|---|---|
| 1 | Temperature (°C) | DHT22 |
| 2 | Humidity (%) | DHT22 |
| 3 | Light Level (0–100%) | LDR ADC mapped |
| 4 | Motion (0/1) | PIR |
| 5 | Relay 1 status (0/1) | Light |
| 6 | Relay 2 status (0/1) | Fan |

ThingSpeak rate limit: 1 update per 15 seconds (free tier).

## Required Arduino Libraries

Install via **Arduino IDE → Tools → Manage Libraries**:

- `DHT sensor library` — Adafruit
- `Adafruit Unified Sensor` — Adafruit
- `ThingSpeak` — MathWorks
- `ArduinoJson` — Benoit Blanchon
- `PubSubClient` — Nick O'Leary (only if using MQTT path instead of HTTP)

## Automation Rules

| Condition | Action |
|---|---|
| `temperature > 35 °C` | Turn Relay 2 ON (fan) |
| `temperature < 30 °C` | Turn Relay 2 OFF |
| `lightLevel < 20 %` | Turn Relay 1 ON (light) |
| `lightLevel > 50 %` | Turn Relay 1 OFF |
| `motion == true` | Log event to ThingSpeak |

Automation can be enabled/disabled via a ThingSpeak field flag read each cycle.

## Local Web Server (optional, LAN only)

| Endpoint | Method | Description |
|---|---|---|
| `/status` | GET | JSON snapshot of all sensors + relay states |
| `/relay/1/on` | POST | Turn Relay 1 on |
| `/relay/1/off` | POST | Turn Relay 1 off |
| `/relay/2/on` | POST | Turn Relay 2 on |
| `/relay/2/off` | POST | Turn Relay 2 off |
