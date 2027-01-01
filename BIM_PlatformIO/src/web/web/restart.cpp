#include <Arduino.h>

#include "../webInterface.hpp"

/**
 * Restart ESP8266
 */
void WebInterface::_webRestart() {
    if(_webIsLogged(true)) {
        _server.send(200, "text/plain", "OK");
        delay(500);
        ESP.restart();
    }
}