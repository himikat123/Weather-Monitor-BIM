#include <Arduino.h>

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showPressure(float pres) {
    int16_t pr = (int16_t)round(pres);

    if(_prevPresOut != pr) {
        char buf[16] = "";
        if(sensors.checkPresHPA(pres) or sensors.checkPresMM(pres)) snprintf(buf, sizeof(buf), "%d%s", pr, config.units_pres() ? lang.mm() : lang.hpa());
        else snprintf(buf, sizeof(buf), "--%s", config.units_pres() ? lang.mm() : lang.hpa());

        _printText(250, 120, 70, config.units_pres() ? 18 : 21, buf, config.units_pres() ? FONT_18 : FONT_21, CENTER, PRESSURE_COLOR);
        _prevPresOut = pr;
    }
}