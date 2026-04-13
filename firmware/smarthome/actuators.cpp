#include "actuators.h"
#include "config.h"

// Relay modules are typically active-LOW: LOW = ON, HIGH = OFF.
// Adjust RELAY_ON / RELAY_OFF if your module is active-HIGH.
static constexpr int RELAY_ON  = LOW;
static constexpr int RELAY_OFF = HIGH;

static bool relayState[3] = {false, false, false}; // index 1 = light, 2 = fan

static int relay_pin(Relay r) {
    return (r == RELAY_LIGHT) ? PIN_RELAY1 : PIN_RELAY2;
}

void actuators_init() {
    pinMode(PIN_RELAY1, OUTPUT);
    pinMode(PIN_RELAY2, OUTPUT);
    digitalWrite(PIN_RELAY1, RELAY_OFF);
    digitalWrite(PIN_RELAY2, RELAY_OFF);
    relayState[RELAY_LIGHT] = false;
    relayState[RELAY_FAN]   = false;
}

void relay_set(Relay relay, bool on) {
    digitalWrite(relay_pin(relay), on ? RELAY_ON : RELAY_OFF);
    relayState[relay] = on;
}

bool relay_get(Relay relay) {
    return relayState[relay];
}

void relay_toggle(Relay relay) {
    relay_set(relay, !relay_get(relay));
}
