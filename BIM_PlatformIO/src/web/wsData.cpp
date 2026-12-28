#include <Arduino.h>
#include <ArduinoJson.h>
#include <TimeLib.h>

#include "./webInterface.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"

void WebInterface::_wsData() {
    JsonDocument doc;

    if(_websocket.available()) {
        String msg = _websocket.read();
        if(msg.length()) {
            doc["state"] = config.account.required() ? ((String(state.secretCode) == msg) ? "OK" : "LOGIN") : "OK";
        }
    }

    doc["runtime"] = millis() / 1000UL;
    doc["heap"]    = ESP.getFreeHeap();
    doc["time"]    = now();

    JsonObject root = doc.as<JsonObject>();
    updateIfNeeded(state.network, root);
    updateIfNeeded(state.bme280, root);
    updateIfNeeded(state.bmp180, root);
    updateIfNeeded(state.sht21, root);
    updateIfNeeded(state.ds18b20, root);
    updateIfNeeded(state.max44009, root);
    updateIfNeeded(state.bh1750, root);
    updateIfNeeded(state.analog, root);
    updateIfNeeded(state.thing, root);
    updateIfNeeded(state.weather, root);
    updateIfNeeded(state.filesystem, root);
    updateIfNeeded(state.battery, root);

    String data;
    data.reserve(1024);
    serializeJson(doc, data);
    _websocket.sendJson(data);
}