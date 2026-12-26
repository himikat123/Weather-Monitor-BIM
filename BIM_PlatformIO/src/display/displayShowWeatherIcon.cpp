#include <Arduino.h>

#include "./display.hpp"
#include "../weather/weather.hpp"

void Display::_showWeatherIcon() {
    unsigned int icon = weather.get_currentIcon();
    bool isDay = weather.get_isDay();
    uint16_t currIcon = isDay ? (icon * 100) : icon;

    if(_prevIcon != currIcon || _forced) {
        if(icon == 3) icon = 2;
        bool diffIcon = (icon == 1 || icon == 2 || icon == 11);
        bool validIcon = (icon == 4 || icon == 9 || icon == 10 || icon == 13 || icon == 50 || diffIcon);

        char name[12] = "loading";
        if(validIcon) snprintf(name, sizeof(name), "%02u%s", icon, diffIcon ? (isDay ? "_d" : "_n") : "");

        char path[32];
        snprintf(path, sizeof(path), "/img/icons/big/%s.jpg", name);
        _showImg(0, 104, path);

        _prevIcon = currIcon;
    }
}