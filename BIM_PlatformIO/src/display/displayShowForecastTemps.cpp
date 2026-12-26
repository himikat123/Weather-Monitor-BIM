#include <Arduino.h>

#include "./display.hpp"
#include "../weather/weather.hpp"

void Display::_showForecastTemps() {
    for(uint8_t i=0; i<3; i++) {
        int tempDay = weather.get_dailyDayTemp(i);
        if(_prevTempDailyMax[i] != tempDay || _forced) {
            _showTemperature(tempDay, i * 106 + 49, 183, FONT_21, TEMPERATURE_COLOR);
            _prevTempDailyMax[i] = tempDay;
        }

        int tempNight = weather.get_dailyNightTemp(i);
        if(_prevTempDailyMin[i] != tempNight || _forced) {
            _showTemperature(tempNight, i * 106 + 49, 203, FONT_21, TEMP_MIN_COLOR);
            _prevTempDailyMin[i] = tempNight;
        }
    }
}