#include <Arduino.h>

#include "./display.hpp"

void Display::_showHumidity(int hum, uint16_t x, uint16_t y) {
    char buf[8] = "";

    if(sensors.checkHum(hum)) sprintf(buf, "%d%%", hum);
    else sprintf(buf, "--%%");

    _printText(x, y, 58, 20, buf, FONT_21, CENTER, HUMIDITY_COLOR);
}

void Display::_showHumidityInside(int hum) {
    if(_prevHumIn != hum) {
        _showHumidity(hum, 264, 58);
        _prevHumIn = hum;
    }
}

void Display::_showHumidityOutside(int hum) {
    if(_prevHumOut != hum) {
        _showHumidity(hum, 164, 119);
        _prevHumOut = hum;
    }
}