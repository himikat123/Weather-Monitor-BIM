#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI
#include "FS.h"
#include <LittleFS.h>

#include "./display.hpp"
#include "../weather/weather.hpp"

void Display::_showDescription() {
    String description = weather.get_description();
    if(_prevDescr != description || _forced) {
        if(_loadedFont != FONT_21) {
            if(_loadedFont != 0) tft.unloadFont();
            tft.loadFont(FONT_21_FILE, LittleFS);
            _loadedFont = FONT_21;
        }

        uint16_t w = tft.textWidth(description);
        _printText(0, 84, 319, 20, description, w > 316 ? FONT_14 : FONT_21, CENTER, TEXT_COLOR);
        _prevDescr = description;
    }
}