#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showBatteryLevel() {
    unsigned int level = 0;

    if(config.display.source.bat.sens()) {
        if(config.display.source.bat.sens() == 1) {
            if(now() - thingspeak.get_updated() < config.thingspeakReceive.expire() * 60) {
                level = thingspeak.get_field(config.display.source.bat.thing());
                if(level == 5) level = 4;
            }
            else level = 0;
        }
    }

    if(_prevBatLevel != level) {
        if(level >= 1 && level <= 4) {
            char buf[30] = "";
            sprintf(buf, "/img/bat/bat%d.jpg", level);
            _showImg(258, 2, buf);
            _prevBatLevel = level;
        }
        else tft.fillRect(258, 2, 32, 21, BG_COLOR);

        _prevBatLevel = level;
    }
}