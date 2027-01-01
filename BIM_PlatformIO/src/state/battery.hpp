#pragma once

#include <ArduinoJson.h> // v7.0.3 https://arduinojson.org/?utm_source=meta&utm_medium=library.properties

struct BatteryState {
    int adc = 0;
    float volt = -1.0;
    uint8_t percent = 0;
    uint8_t level = 0; 
    bool updated = false;

    void toJson(JsonObject o) const {
        JsonObject bt = o["battery"].to<JsonObject>();
        bt["adc"] = adc;
        bt["volt"] = volt;
        bt["percent"] = percent;
        bt["level"] = level;
    }
};