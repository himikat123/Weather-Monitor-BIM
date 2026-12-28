#include <Arduino.h>
#include <TimeLib.h> // v1.6.1 https://playground.arduino.cc/Code/Time/

#include "./display.hpp"
#include "../languages/languages.hpp"

void Display::_showWeekday() {
    if(_prevWeekday != weekday() || _forced) {
        _printText(146, 6, 30, 20, lang.weekdayShortName(weekday()), FONT_21, LEFT, CLOCK_COLOR);
    }
}

void Display::_showWeekdays() {
    if(_prevWeekday != weekday() || _forced) {
        unsigned int wd = weekday();
        for(uint8_t i=0; i<3; i++) {
            _printText(i * 106 + 33, 168, 40, 16, lang.weekdayShortName(wd), FONT_14, CENTER, TEXT_COLOR);
            if(++wd > 7) wd = 1;
        }
        _prevWeekday = weekday();
    }
}