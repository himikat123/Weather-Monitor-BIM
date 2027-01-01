#include <Arduino.h>

#include "./display.hpp"
#include "../validation/validate.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"

void Display::_showHumidity(int hum, uint16_t x, uint16_t y) {
    char buf[8] = "";

    if(validate.hum(hum)) sprintf(buf, "%d%%", hum);
    else sprintf(buf, "--%%");

    _printText(x, y, 58, 20, buf, FONT_21, CENTER, HUMIDITY_COLOR);
}

void Display::_showHumidityInside() {
    int hum = agregateLcdData.humIn();
    if(_prevHumIn != hum  || _forced) {
        _showHumidity(hum, 264, 58);
        _prevHumIn = hum;
    }
}

void Display::_showHumidityOutside() {
    int hum = agregateLcdData.humOut();
    if(_prevHumOut != hum || _forced) {
        _showHumidity(hum, 164, 119);
        _prevHumOut = hum;
    }
}