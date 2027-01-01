#include <Arduino.h>

#include "./display.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"
#include "../validation/validate.hpp"

void Display::_showTemperature(float temp, uint16_t x, uint16_t y, uint8_t font, uint16_t color) {
    char buf[12] = "";

    if(validate.temp(temp)) snprintf(buf, sizeof(buf), "%d°C", (int)round(temp));
    else snprintf(buf, sizeof(buf), "--°C");

    _printText(x, y, font == FONT_29 ? 70 : 56, font == FONT_29 ? 26 : 20, buf, font, CENTER, color);
}

void Display::_showTemperatureInside() {
    float temp = agregateLcdData.tempIn();
    int t = (int)round(temp);

    if(_prevTempIn != t || _forced) {
        _showTemperature(temp, 173, 53, FONT_29, TEMPERATURE_COLOR);
        _prevTempIn = t;
    }
}

void Display::_showTemperatureOutside() {
    float temp = agregateLcdData.tempOut();
    int t = (int)round(temp);

    if(_prevTempOut != t || _forced) {
        _showTemperature(temp, 71, 113, FONT_29, TEMPERATURE_COLOR);
        _prevTempOut = t;
    }

    uint8_t tempSign = (temp < 0.0f) ? 1 : 2;
    if(_prevTempColor != tempSign || _forced) {
        char path[24];
        snprintf(path, sizeof(path), "/img/symb/temp%c.jpg", tempSign == 1 ? '-' : '+');
        _showImg(62, 104, path);
        _prevTempColor = tempSign;
    }
}