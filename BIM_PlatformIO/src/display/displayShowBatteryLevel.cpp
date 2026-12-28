#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"
#include "../config/config.hpp"
#include "../validation/validate.hpp"
#include "../agregateData/lcdData/agregateLcdData.hpp"

void Display::_showBatteryLevel() {
    uint8_t bat = agregateLcdData.batteryLevel();
    if(_prevBatLevel != bat || _forced) {
        if(validate.batLvl(bat)) {
            char path[24];
            snprintf(path, sizeof(path), "/img/bat/bat%d.jpg", bat);
            _showImg(258, 4, path);
        }
        else tft.fillRect(258, 4, 32, 21, BG_COLOR);
        _prevBatLevel = bat;
    }
}