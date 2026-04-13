#include <WiFi.h>
#include <ArduinoOTA.h>
#include "config.h"
#include "sensors.h"
#include "actuators.h"
#include "thingspeak.h"
#include "automation.h"
#include "webserver.h"

// ── State ─────────────────────────────────────────────────────────────────────
static WiFiClient  wifiClient;
static SensorData  lastData;
static bool        automationEnabled = true;

static unsigned long lastSendMs  = 0;
static unsigned long lastReadMs  = 0;
static unsigned long lastWifiMs  = 0;

// ── WiFi ──────────────────────────────────────────────────────────────────────

static void wifi_connect() {
    if (WiFi.status() == WL_CONNECTED) return;

    unsigned long now = millis();
    if (now - lastWifiMs < WIFI_RETRY_MS) return;
    lastWifiMs = now;

    Serial.print("[WiFi] Connecting to ");
    Serial.println(WIFI_SSID);
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    unsigned long deadline = millis() + 10000UL;
    while (WiFi.status() != WL_CONNECTED && millis() < deadline) {
        delay(200);
        Serial.print('.');
    }
    Serial.println();

    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("[WiFi] Connected — IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("[WiFi] Failed — will retry");
    }
}

// ── LED blink ─────────────────────────────────────────────────────────────────

static void blink_ok() {
    for (int i = 0; i < 3; i++) {
        digitalWrite(PIN_LED, HIGH);
        delay(80);
        digitalWrite(PIN_LED, LOW);
        delay(80);
    }
}

static void blink_error() {
    for (int i = 0; i < 6; i++) {
        digitalWrite(PIN_LED, HIGH);
        delay(40);
        digitalWrite(PIN_LED, LOW);
        delay(40);
    }
}

// ── OTA ───────────────────────────────────────────────────────────────────────

static void ota_init() {
    ArduinoOTA.setHostname(OTA_HOSTNAME);
    ArduinoOTA.onStart([]() {
        Serial.println("[OTA] Update starting");
    });
    ArduinoOTA.onEnd([]() {
        Serial.println("[OTA] Done");
    });
    ArduinoOTA.onError([](ota_error_t err) {
        Serial.printf("[OTA] Error[%u]\n", err);
    });
    ArduinoOTA.begin();
}

// ── setup() ───────────────────────────────────────────────────────────────────

void setup() {
    Serial.begin(115200);
    Serial.println("[boot] SmartHome ESP32 starting");

    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);

    sensors_init();
    actuators_init();

    wifi_connect();

    if (WiFi.status() == WL_CONNECTED) {
        ts_init(wifiClient);
        ota_init();
        webserver_init();
        Serial.print("[web] Local server: http://");
        Serial.println(WiFi.localIP());
    }
}

// ── loop() ────────────────────────────────────────────────────────────────────

void loop() {
    // Keep WiFi alive
    wifi_connect();

    if (WiFi.status() != WL_CONNECTED) {
        delay(100);
        return;
    }

    ArduinoOTA.handle();
    webserver_handle();

    unsigned long now = millis();

    // ── Read ThingSpeak relay commands every READ_INTERVAL_MS ─────────────────
    if (now - lastReadMs >= READ_INTERVAL_MS) {
        lastReadMs = now;

        bool r1, r2;
        if (ts_read_relay_commands(r1, r2)) {
            // Cloud overrides local state only when automation is disabled
            if (!automationEnabled) {
                relay_set(RELAY_LIGHT, r1);
                relay_set(RELAY_FAN,   r2);
            }
        }
    }

    // ── Read sensors + run automation + send to ThingSpeak ────────────────────
    if (now - lastSendMs >= SEND_INTERVAL_MS) {
        lastSendMs = now;

        lastData = sensors_read();

        if (lastData.valid) {
            Serial.printf("[sensor] T=%.1f°C  H=%.1f%%  L=%.0f%%  M=%d\n",
                lastData.temperature, lastData.humidity,
                lastData.lightLevel,  lastData.motionDetected);
        } else {
            Serial.println("[sensor] DHT read failed");
        }

        automation_run(lastData, automationEnabled);
        webserver_update_data(lastData);

        int code = ts_send(lastData);
        if (code == 200) {
            Serial.println("[ts] Sent OK");
            blink_ok();
        } else {
            Serial.printf("[ts] Send failed, HTTP %d\n", code);
            blink_error();
        }
    }
}
