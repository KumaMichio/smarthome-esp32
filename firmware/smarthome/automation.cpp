#include "automation.h"
#include "actuators.h"
#include "config.h"

void automation_run(const SensorData &d, bool automationEnabled) {
    if (!automationEnabled || !d.valid) return;

    // ── Fan rule (hysteresis) ─────────────────────────────────────────────────
    if (d.temperature > TEMP_FAN_ON) {
        relay_set(RELAY_FAN, true);
    } else if (d.temperature < TEMP_FAN_OFF) {
        relay_set(RELAY_FAN, false);
    }
    // Between TEMP_FAN_OFF and TEMP_FAN_ON: keep current state (hysteresis band).

    // ── Light rule (hysteresis) ───────────────────────────────────────────────
    if (d.lightLevel < LIGHT_LAMP_ON) {
        relay_set(RELAY_LIGHT, true);
    } else if (d.lightLevel > LIGHT_LAMP_OFF) {
        relay_set(RELAY_LIGHT, false);
    }
}
