#include <Arduino.h>

#include "./display.hpp"
#include "../weather/weather.hpp"
#include "../validation/validate.hpp"
#include "../languages/languages.hpp"

void Display::_showWindSpeed() {
    int windSpeed = (int)round(weather.get_currentWindSpeed());
    if(_prevWindSpeed != windSpeed || _forced) {
        char buf[12];
        if(validate.windSpeed(windSpeed)) {
            snprintf(buf, sizeof(buf), "%d%s", windSpeed, lang.ms());
        } 
        else snprintf(buf, sizeof(buf), "--");
        _printText(93, 146, 40, 16, buf, FONT_14, CENTER, TEXT_COLOR);
        _prevWindSpeed = windSpeed;
    }
}