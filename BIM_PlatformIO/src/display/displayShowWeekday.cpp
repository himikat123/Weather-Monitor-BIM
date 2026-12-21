
#include <Arduino.h>

#include "./display.hpp"

void Display::_showWeekday(const String& wd) {
    if(_prevWeekday != wd) {
        _printText(146, 6, 40, 20, wd, FONT_21, LEFT, CLOCK_COLOR);
        _prevWeekday = wd;
    }
}