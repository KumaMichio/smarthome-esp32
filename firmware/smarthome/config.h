#pragma once

// ── WiFi ─────────────────────────────────────────────────────────────────────
#define WIFI_SSID         "your_wifi_ssid"
#define WIFI_PASSWORD     "your_wifi_password"

// ── ThingSpeak ────────────────────────────────────────────────────────────────
#define TS_CHANNEL_ID     123456UL
#define TS_WRITE_API_KEY  "your_write_api_key"
#define TS_READ_API_KEY   "your_read_api_key"

// ThingSpeak field numbers
#define TS_FIELD_TEMP     1
#define TS_FIELD_HUM      2
#define TS_FIELD_LIGHT    3
#define TS_FIELD_MOTION   4
#define TS_FIELD_RELAY1   5
#define TS_FIELD_RELAY2   6

// ── Pins ──────────────────────────────────────────────────────────────────────
#define PIN_DHT           4
#define PIN_PIR           14
#define PIN_LDR           34
#define PIN_RELAY1        26
#define PIN_RELAY2        27
#define PIN_LED           2   // built-in LED

// ── Automation thresholds ─────────────────────────────────────────────────────
#define TEMP_FAN_ON       35.0f   // °C — turn fan ON
#define TEMP_FAN_OFF      30.0f   // °C — turn fan OFF
#define LIGHT_LAMP_ON     20.0f   // % — turn light ON
#define LIGHT_LAMP_OFF    50.0f   // % — turn light OFF

// ── Timing ───────────────────────────────────────────────────────────────────
#define SEND_INTERVAL_MS  15000UL  // ThingSpeak free tier minimum: 15 s
#define READ_INTERVAL_MS  10000UL  // Poll relay commands from ThingSpeak
#define WIFI_RETRY_MS     5000UL   // Delay between WiFi reconnect attempts
#define OTA_HOSTNAME      "smarthome-esp32"
