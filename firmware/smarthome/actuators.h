#pragma once
#include <Arduino.h>

// Relay channels
enum Relay : uint8_t {
    RELAY_LIGHT = 1,
    RELAY_FAN   = 2
};

void actuators_init();
void relay_set(Relay relay, bool on);
bool relay_get(Relay relay);
void relay_toggle(Relay relay);
