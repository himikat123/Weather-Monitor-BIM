#include <Arduino.h>
#include "FS.h"
#include <LittleFS.h>

#include "../webInterface.hpp"
#include "../../state/state.hpp"
#include "../../config/config.hpp"

/**
 * Restore default config
 */
void WebInterface::_webDefault() {
    if(_webIsLogged(true)) {
        if(_server.hasArg("config") && _server.arg("config") == "default") {
            char ibuffer[64];
            if(LittleFS.exists("/config.json")) LittleFS.remove("/config.json");
            File def = LittleFS.open("/defaultConfig.json", "r");
            File cfg = LittleFS.open("/config.json", "w");
            if(def && cfg) {
                while(def.available()) {
                    size_t i = def.readBytes(ibuffer, sizeof(ibuffer));
                    cfg.write((uint8_t*)ibuffer, i);
                }
                cfg.close();
                def.close();
                config.readConfig();
                state.filesystem.fsInfoUpdate = true;
                _server.send(200, "text/plain", "OK");
            }
            else {
                if(cfg) cfg.close();
                if(def) def.close();
                _server.send(200, "text/plain", "error");
            }
        }
        else _server.send(200, "text/plain", "bad args");
    }
}