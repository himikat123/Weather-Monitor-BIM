#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"
#include "../weather/weather.hpp"

void Display::_showWindDirection() {
    int wDir = weather.get_currentWindDir();
    int dirIdx = (wDir >= 0 && wDir <= 360) ? (((wDir + 22) / 45) % 8) : -1;

    if(_prevWindDirection != dirIdx || _forced) {
        if(dirIdx >= 0) {
            static const char* const dirs[8] = {"n", "ne", "e", "se", "s", "sw", "w", "nw"};
            char path[24];
            snprintf(path, sizeof(path), "/img/wind/%s.jpg", dirs[dirIdx]);
            _showImg(133, 143, path);
        }
        else tft.fillRect(133, 143, 16, 16, BG_COLOR);

        _prevWindDirection = dirIdx;
    }
}