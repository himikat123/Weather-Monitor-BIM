#include <Arduino.h>

#include "./display.hpp"

void Display::_showTemperature(float temp, uint16_t x, uint16_t y, uint8_t font, uint16_t color) {
    char buf[10] = "";

    if(sensors.checkTemp(temp)) sprintf(buf, "%d°C", (int)round(temp));
    else sprintf(buf, "--°C");

    _printText(x, y, font == FONT_29 ? 70 : 56, font == FONT_29 ? 26 : 20, buf, font, CENTER, color);
}

void Display::_showTemperatureInside(float temp) {
    int16_t t = (int16_t)round(temp);
    
    if(_prevTempIn != t) {
        _showTemperature(temp, 173, 53, FONT_29, TEMPERATURE_COLOR);
        _prevTempIn = t;
    }
}

void Display::_showTemperatureOutside(float temp) {
    int16_t t = (int16_t)round(temp);

    if(_prevTempOut != t) {
        _showTemperature(temp, 71, 113, FONT_29, TEMPERATURE_COLOR);
        _prevTempOut = t;

        if(t < 0) {
            if(_prevTempColor != 1) _showImg(62, 104, "/img/symb/temp-.jpg");
            _prevTempColor = 1;
        }
        else {
            if(_prevTempColor != 2) _showImg(62, 104, "/img/symb/temp+.jpg");
            _prevTempColor = 2;
        }
    }
}