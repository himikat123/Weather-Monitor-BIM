#include <Arduino.h>

#include "./display.hpp"
#include "../config/config.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"
#include "../validation/validate.hpp"
#include "../languages/languages.hpp"

void Display::_showPressure() {
    float pres = agregateLcdData.presOut();
    int pr = (int)round(pres);

    if(_prevPresOut != pr || _forced) {
        char buf[16] = "";
        const char* unit = config.units_pres() ? lang.mm() : lang.hpa();
        if(validate.presANY(pres)) snprintf(buf, sizeof(buf), "%d%s", pr, unit);
        else snprintf(buf, sizeof(buf), "--%s", unit);

        _printText(250, 120, 70, config.units_pres() ? 18 : 21, buf, config.units_pres() ? FONT_18 : FONT_21, CENTER, PRESSURE_COLOR);
        _prevPresOut = pr;
    }
}