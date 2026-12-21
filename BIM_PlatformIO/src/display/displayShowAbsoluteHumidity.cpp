#include <Arduino.h>

#include "./display.hpp"

void Display::_showAbsoluteHumidity(float temp, float hum) {
    char buf[16] = "";
    float ah = sensors.absoluteHum(temp, hum);

    if(_prevVolt != ah) {
        if(!sensors.checkAbsHum(ah)) snprintf(buf, sizeof(buf), "--%s", lang.gpm());
        else snprintf(buf, sizeof(buf), "%.1f%s", ah, lang.gpm());

        _printText(198, 10, 58, 16, buf, FONT_14, RIGHT, BATTERY_COLOR);
        _prevVolt = ah;
    }
}