#include "webserver.h"
#include "actuators.h"
#include "config.h"
#include <WebServer.h>
#include <ArduinoJson.h>

static WebServer server(80);
static SensorData _latest;

// ── Helper ────────────────────────────────────────────────────────────────────

static void send_json(int code, const String &body) {
    server.send(code, "application/json", body);
}

static String build_status_json() {
    StaticJsonDocument<256> doc;
    doc["temperature"]  = _latest.temperature;
    doc["humidity"]     = _latest.humidity;
    doc["lightLevel"]   = _latest.lightLevel;
    doc["motion"]       = _latest.motionDetected;
    doc["relay1"]       = relay_get(RELAY_LIGHT);
    doc["relay2"]       = relay_get(RELAY_FAN);
    String out;
    serializeJson(doc, out);
    return out;
}

// ── Route handlers ─────────────────────────────────────────────────────────────

static void handle_status() {
    send_json(200, build_status_json());
}

static void handle_relay(Relay r, bool on) {
    relay_set(r, on);
    StaticJsonDocument<64> doc;
    doc["relay"]  = (int)r;
    doc["state"]  = on;
    String out;
    serializeJson(doc, out);
    send_json(200, out);
}

static void handle_not_found() {
    send_json(404, "{\"error\":\"not found\"}");
}

// ── Public API ────────────────────────────────────────────────────────────────

void webserver_init() {
    server.on("/status",      HTTP_GET,  handle_status);
    server.on("/relay/1/on",  HTTP_POST, []{ handle_relay(RELAY_LIGHT, true);  });
    server.on("/relay/1/off", HTTP_POST, []{ handle_relay(RELAY_LIGHT, false); });
    server.on("/relay/2/on",  HTTP_POST, []{ handle_relay(RELAY_FAN,   true);  });
    server.on("/relay/2/off", HTTP_POST, []{ handle_relay(RELAY_FAN,   false); });
    server.onNotFound(handle_not_found);
    server.begin();
}

void webserver_handle() {
    server.handleClient();
}

void webserver_update_data(const SensorData &d) {
    _latest = d;
}
