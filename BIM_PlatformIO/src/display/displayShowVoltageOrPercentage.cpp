#include <Arduino.h>

#include "./display.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"

void Display::_showVoltageOrPercentage() {
    String volt = agregateLcdData.voltage();
    if(_prevVolt != volt || _forced) {
        _printText(198, 10, 58, 16, volt, FONT_14, RIGHT, BATTERY_COLOR);
        _prevVolt = volt;
    }
}