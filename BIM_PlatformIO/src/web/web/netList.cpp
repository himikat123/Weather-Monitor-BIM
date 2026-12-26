#include <Arduino.h>

#include "../webInterface.hpp"
#include "../../network/network.hpp"

/**
 * Scan available networks 
 */
void WebInterface::_webNetlist() {
    if(_webIsLogged(true)) {
        network.requestScan();
        _server.send(200, "text/plain", "OK");
    }
}