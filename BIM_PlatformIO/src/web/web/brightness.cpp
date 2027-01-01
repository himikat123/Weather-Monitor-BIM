#include <Arduino.h>

#include "../webInterface.hpp"
#include "../../config/config.hpp"

/**
 * Brightness adjust
 */
void WebInterface::_webBright() {
    if(_webIsLogged(true)) {
        if(_server.hasArg("bright")) {
            config.display.brightness.setBright((_server.arg("bright")).toInt());
            _server.send(200, "text/plain", "OK");
        }
        else _server.send(200, "text/plain", "ERROR");
    }
}

/**
 * Ambient light sensor sensitivity adjust
 */
void WebInterface::_webSensitivity() {
    if(_webIsLogged(true)) {
        if(_server.hasArg("bright")) {
            config.display.lightSensor.setSensitivity((_server.arg("bright")).toInt());
            _server.send(200, "text/plain", "OK");
        }
        else _server.send(200, "text/plain", "ERROR");
    }
}