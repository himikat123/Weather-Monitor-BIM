#include <Arduino.h>

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showComfort(unsigned int comfort) {
    if(_prevComfort != comfort) {
        if(config.display.source.descr() == 1) {
            _printText(145, 28, 175, 16, lang.comfort(global.comfort), FONT_14, CENTER, TEXT_COLOR);
        }

        _prevComfort = comfort;
    }
}