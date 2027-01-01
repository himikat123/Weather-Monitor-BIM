#include <Arduino.h>

#include "./display.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"

void Display::_showVoltageOrPercentage() {
    String volt = agregateLcdData.voltage();
    if(_prevVolt != volt || _forced) {
        _printText(180, 10, 74, 16, volt, FONT_14, RIGHT, BATTERY_COLOR);
        _prevVolt = volt;
    }
}