#include <Arduino.h>

#include "./display.hpp"

void Display::_showDewPoint(float temp, float hum) {
    char buf[16] = "";
    float dp = sensors.dewPoint(temp, hum);

    if(_prevVolt != dp) {
        if(!sensors.checkDewPoint(dp, temp)) snprintf(buf, sizeof(buf), "--°C");
        else snprintf(buf, sizeof(buf), "%.1f°C", dp);

        _printText(198, 10, 58, 16, buf, FONT_14, RIGHT, BATTERY_COLOR);
        _prevVolt = dp;
    }
}