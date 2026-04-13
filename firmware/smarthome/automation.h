#pragma once
#include "sensors.h"

// Run all automation rules against the latest sensor data.
// Directly calls relay_set() when a rule fires.
// automationEnabled: when false, rules are skipped (manual control only).
void automation_run(const SensorData &d, bool automationEnabled);
