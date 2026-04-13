#pragma once
#include <Arduino.h>

struct SensorData {
    float temperature;   // °C,  NAN if read failed
    float humidity;      // %,   NAN if read failed
    float lightLevel;    // 0–100 %, derived from ADC
    bool  motionDetected;
    bool  valid;         // false if DHT read failed
};

void     sensors_init();
SensorData sensors_read();
