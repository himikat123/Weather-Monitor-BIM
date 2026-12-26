#include <Arduino.h>

#include "./display.hpp"
#include "../config/config.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"

void Display::_showComfort() {
    String comfort = agregateLcdData.comfort();
    if(_prevComfort != comfort || _forced) {
        if(config.display.source.descr() == 1) {
            _printText(145, 28, 174, 16, comfort, FONT_14, CENTER, TEXT_COLOR);
        }
        _prevComfort = comfort;
    }
}