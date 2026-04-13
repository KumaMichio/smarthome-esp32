#pragma once
#include "sensors.h"

// Start the local HTTP server on port 80.
void webserver_init();

// Call every loop() iteration — handles incoming requests.
void webserver_handle();

// The main sketch must update this with the latest sensor snapshot
// so the web server can serve fresh data without re-reading sensors.
void webserver_update_data(const SensorData &d);
