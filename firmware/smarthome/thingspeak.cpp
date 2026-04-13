#include "thingspeak.h"
#include "config.h"
#include <ThingSpeak.h>

static WiFiClient *_client = nullptr;

void ts_init(WiFiClient &client) {
    _client = &client;
    ThingSpeak.begin(client);
}

int ts_send(const SensorData &d) {
    if (!d.valid) return -1;

    ThingSpeak.setField(TS_FIELD_TEMP,   d.temperature);
    ThingSpeak.setField(TS_FIELD_HUM,    d.humidity);
    ThingSpeak.setField(TS_FIELD_LIGHT,  d.lightLevel);
    ThingSpeak.setField(TS_FIELD_MOTION, (int)d.motionDetected);
    ThingSpeak.setField(TS_FIELD_RELAY1, (int)relay_get(RELAY_LIGHT));
    ThingSpeak.setField(TS_FIELD_RELAY2, (int)relay_get(RELAY_FAN));

    int code = ThingSpeak.writeFields(TS_CHANNEL_ID, TS_WRITE_API_KEY);
    return code;
}

bool ts_read_relay_commands(bool &out_relay1, bool &out_relay2) {
    int r1 = ThingSpeak.readIntField(TS_CHANNEL_ID, TS_FIELD_RELAY1, TS_READ_API_KEY);
    int r2 = ThingSpeak.readIntField(TS_CHANNEL_ID, TS_FIELD_RELAY2, TS_READ_API_KEY);

    int status = ThingSpeak.getLastReadStatus();
    if (status != 200) return false;

    out_relay1 = (r1 == 1);
    out_relay2 = (r2 == 1);
    return true;
}
