#include <Arduino.h>

#include "./display.hpp"
#include "../validation/validate.hpp"
#include "../languages/languages.hpp"
#include "../weather/weather.hpp"

void Display::_showForecastWinds() {
    for(uint8_t i=0; i<3; i++) {
        int wind = weather.get_dailyWindSpeed(i);
        if(_prevWindSpeedDaily[i] != wind || _forced) {
            char buf[12];
            if(validate.windSpeed(wind)) snprintf(buf, sizeof(buf), "%d%s", wind, lang.ms());
            else snprintf(buf, sizeof(buf), "--");
            _printText(i * 106 + 31, 224, 44, 15, buf, FONT_14, CENTER, TEXT_COLOR);
            _prevWindSpeedDaily[i] = wind;
        }
    }
}