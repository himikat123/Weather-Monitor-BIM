#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI
#include <TimeLib.h> // v1.6.1 https://playground.arduino.cc/Code/Time/

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showTime() {
    uint8_t tHour = config.clock.format() > 1 ? hour() : hourFormat12();
    uint8_t tMinute = minute();

    if(_prevTHour != tHour || _prevTMinute != tMinute || _forced) {
        uint8_t hr = (tHour < 24) ? tHour : 0;
        uint8_t mn = (tMinute < 60) ? tMinute : 0;

        uint8_t digits[4] = {
            (uint8_t)((hr < 10 && config.clock.format() % 2 == 0) ? 10 : (hr / 10)),
            (uint8_t)(hr % 10),
            (uint8_t)(mn / 10),
            (uint8_t)(mn % 10)
        };
        const uint16_t posX[4] = {0, 33, 77, 109};

        for(uint8_t i=0; i<4; i++) {
            if(_prevDigits[i] != digits[i] || _forced) {
                if(digits[i] == 10) tft.fillRect(posX[i], 0, 32, 78, BG_COLOR);
                else {
                    uint8_t safeDigit = (digits[i] <= 9) ? digits[i] : 0;
                    char path[24];
                    snprintf(path, sizeof(path), "/img/digits/%d.jpg", safeDigit);
                    _showImg(posX[i], 0, path);
                }
                _prevDigits[i] = digits[i];
            }
        }

        _prevTHour = tHour;
        _prevTMinute = tMinute;
    }
}

/**
 * Display clock points
 */
void Display::clockPoints() {
    bool points = (millis() % 1000) > 500;
    if(_prevClockPoints != points || _forced) {
        tft.fillSmoothCircle(70, 24, 3, points ? HUMIDITY_COLOR : BG_COLOR, BG_COLOR);
        tft.fillSmoothCircle(70, 52, 3, points ? HUMIDITY_COLOR : BG_COLOR, BG_COLOR);
        _prevClockPoints = points;
    }
}