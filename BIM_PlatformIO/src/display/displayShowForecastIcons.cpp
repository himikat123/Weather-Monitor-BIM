#include <Arduino.h>

#include "./display.hpp"
#include "../weather/weather.hpp"
#include "../languages/languages.hpp"

void Display::_showForecastIcons() {
    for(uint8_t i=0; i<3; i++) {
        int icon = weather.get_dailyIcon(i);
        if(_prevDailyIcon[i] != icon || _forced) {
            int origIcon = icon;
            if(icon == 3) icon = 2;

            char name[8] = "loading";
            if(icon == 1 || icon == 2 || icon == 4 || icon == 9 || icon == 10 || icon == 11 || icon == 13 || icon == 50) {
                snprintf(name, sizeof(name), "%02d", icon);
            }

            char path[32];
            snprintf(path, sizeof(path), "/img/icons/small/%s.jpg", name);
            _showImg(i * 106 + 7, 183, path);

            _prevDailyIcon[i] = origIcon;
        }
    }
}
