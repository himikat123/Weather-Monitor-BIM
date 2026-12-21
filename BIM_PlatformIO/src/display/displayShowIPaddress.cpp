#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showIPaddress() {
    String IPaddress = global.apMode ? config.accessPoint.ip() : WiFi.localIP().toString();

    if(_prevIPaddress != IPaddress) {
        _printText(186, 148, 133, 16, IPaddress, FONT_14, RIGHT, TEXT_COLOR);
        _prevIPaddress = IPaddress;
    }
}