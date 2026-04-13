#pragma once
#include "sensors.h"
#include "actuators.h"
#include <WiFi.h>

// Must be called once after WiFi is connected.
void ts_init(WiFiClient &client);

// Send all sensor + relay states. Returns HTTP status code (200 = OK).
int  ts_send(const SensorData &d);

// Read the relay command fields from ThingSpeak.
// Writes the desired states into out_relay1 and out_relay2.
// Returns true on success.
bool ts_read_relay_commands(bool &out_relay1, bool &out_relay2);
