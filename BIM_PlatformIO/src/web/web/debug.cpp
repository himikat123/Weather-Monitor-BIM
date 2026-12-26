#include <Arduino.h>

#include "../webInterface.hpp"
#include "../../state/state.hpp"

void WebInterface::_webDebugWeather() {
    state.debugWether = true;
    _server.send(200, "text/plain", "OK");
}