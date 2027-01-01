#include <Arduino.h>
#include <ArduinoJson.h>
#include <TimeLib.h>

#include "../webInterface.hpp"
#include "../../globals.hpp"
#include "../../state/state.hpp"

/**
 * Send sensors data via AJAX
 */
void WebInterface::_webSens() {
    JsonDocument json;
    state.toJson(json);
    json["state"] = _webIsLogged(false) ? "OK" : "LOGIN";
    json["fw"] = FW;
    json["runtime"] = millis() / 1000UL;
    json["heap"] = ESP.getFreeHeap();
    json["time"] = now();

    String data;
    data.reserve(1024);
    serializeJson(json, data);
    _server.send(200, "application/json", data);
}