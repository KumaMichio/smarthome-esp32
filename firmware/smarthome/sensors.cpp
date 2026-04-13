#include "sensors.h"
#include "config.h"
#include <DHT.h>

static DHT dht(PIN_DHT, DHT22);

void sensors_init() {
    dht.begin();
    pinMode(PIN_PIR, INPUT);
    // PIN_LDR is ADC-only — no pinMode needed for analogRead
}

SensorData sensors_read() {
    SensorData d;

    d.temperature    = dht.readTemperature();
    d.humidity       = dht.readHumidity();
    d.motionDetected = digitalRead(PIN_PIR) == HIGH;

    // LDR: higher ADC value → darker room.
    // ESP32 ADC is 12-bit (0–4095). Invert so 100% = full brightness.
    int raw        = analogRead(PIN_LDR);
    d.lightLevel   = 100.0f - (raw / 4095.0f * 100.0f);

    d.valid = !(isnan(d.temperature) || isnan(d.humidity));

    return d;
}
