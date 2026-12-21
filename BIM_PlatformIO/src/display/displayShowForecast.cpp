#include <Arduino.h>

#include "./display.hpp"

void Display::_showForecast(uint16_t x, uint8_t num, int icon, float tempMax, float tempMin, float wind, const String& wd) {
    if(_prevDailyIcon[num] != icon) {
        int origIcon = icon;
        char buf[30];
        bool validIcon = false;

        if(icon == 3) icon = 2;
        if(icon == 1 || icon == 2 || icon == 4 || icon == 9 || icon == 10 || icon == 11 || icon == 13 || icon == 50) validIcon = true;

        if(validIcon) snprintf(buf, sizeof(buf), "/img/icons/small/%02d.jpg", icon);
        else snprintf(buf, sizeof(buf), "/img/icons/small/loading.jpg");

        _showImg(x + 5, 183, buf);
        _prevDailyIcon[num] = origIcon;
    }

    if(_prevDailyWeekday[num] != wd) {
        _printText(x + 33, 168, 40, 16, wd, FONT_14, CENTER, TEXT_COLOR);
        _prevDailyWeekday[num] = wd;
    }

    int tMax = round(tempMax);
    if(_prevTempDailyMax[num] != tMax) {
        _showTemperature(tMax, x + 49, 183, FONT_21, TEMPERATURE_COLOR);
        _prevTempDailyMax[num] = tMax;
    }

    int tMin = round(tempMin);
    if(_prevTempDailyMin[num] != tMin) {
        _showTemperature(tMin, x + 49, 203, FONT_21, TEMP_MIN_COLOR);
        _prevTempDailyMin[num] = tMin;
    }

    int wnd = round(wind);
    if(_prevWindSpeedDaily[num] != wnd) {
        char buf[12];
        if(!weather.checkWind(wnd)) snprintf(buf, sizeof(buf), "--%s", lang.ms());
        else snprintf(buf, sizeof(buf), "%d%s", wnd, lang.ms());
        _printText(x + 31, 224, 44, 15, buf, FONT_14, CENTER, TEXT_COLOR);
        _prevWindSpeedDaily[num] = wnd;
    }
}