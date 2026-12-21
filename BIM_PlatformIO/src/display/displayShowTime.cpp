#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showTime(uint8_t hr, uint8_t mn) {
    int currTime = hr * 100 + mn;

    if(_prevTime != currTime) {
        char buf[24] = "";
        if(hr >= 0 && hr < 24) {
            sprintf(buf, "/img/digits/%d.jpg", hr / 10);

            if(config.clock.format() % 2 == 0 && hr < 10) {
                tft.fillRect(0, 0, 32, 78, BG_COLOR);
            }
            else _showImg(0, 0, buf);

            snprintf(buf, sizeof(buf), "/img/digits/%d.jpg", hr % 10);
            _showImg(33, 0, buf);
        }

        if(mn >=0 && mn < 60) {
            snprintf(buf, sizeof(buf), "/img/digits/%d.jpg", mn / 10);
            _showImg(77, 0, buf);

            snprintf(buf, sizeof(buf), "/img/digits/%d.jpg", mn % 10);
            _showImg(109, 0, buf);
        }
    
        _prevTime = currTime;
    }
}

void Display::clockPoints() {
    if(_prevClockPoints != global.clockPoints) {
        tft.fillCircle(70, 24, 3, global.clockPoints ? CLOCK_COLOR : BG_COLOR);
        tft.fillCircle(70, 52, 3, global.clockPoints ? CLOCK_COLOR : BG_COLOR);
        _prevClockPoints = global.clockPoints;
    }
}