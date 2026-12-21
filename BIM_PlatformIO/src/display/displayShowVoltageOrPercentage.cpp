#include <Arduino.h>

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showVoltageOrPercentage(float v, int prc) {
    char buf[10] = "";

    if(config.display.source.volt.thingType() == 0) { // Voltage
        if(_prevVolt != v) {
            if(!sensors.checkBatVolt(v)) sprintf(buf, "--%s", lang.v());
            else sprintf(buf, "%.2f%s", v, lang.v());

            _printText(198, 10, 58, 16, buf, FONT_14, RIGHT, BATTERY_COLOR);
            _prevVolt = v;
        }
    }

    else if(config.display.source.volt.thingType() == 1) { // Percentage
        if(_prevPercent != prc) {
            if(!sensors.checkBatPercent(prc)) sprintf(buf, "--%%");
            else sprintf(buf, "%d%%", prc);
            
            _printText(198, 10, 58, 16, buf, FONT_14, RIGHT, BATTERY_COLOR);
            _prevPercent = prc;
        }
    }
}