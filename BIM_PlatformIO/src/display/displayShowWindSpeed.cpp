#include <Arduino.h>

#include "./display.hpp"

void Display::_showWindSpeed(int8_t windSpeed) {
    if(_prevWindSpeed != windSpeed) {
        char buf[10] = "";

        if(!weather.checkWind(windSpeed)) snprintf(buf, sizeof(buf), "--%s", lang.ms());
        else snprintf(buf, sizeof(buf), "%d%s", windSpeed, lang.ms());

        _printText(93, 146, 40, 16, buf, FONT_14, LEFT, TEXT_COLOR);
        _prevWindSpeed = windSpeed;
    }
}