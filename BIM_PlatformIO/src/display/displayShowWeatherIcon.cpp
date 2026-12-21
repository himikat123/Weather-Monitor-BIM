#include <Arduino.h>

#include "./display.hpp"

void Display::_showWeatherIcon(unsigned int icon, bool isDay) {
    uint16_t currIcon = isDay ? (icon * 100) : icon;

    if(_prevIcon != currIcon) {
        char buf[30];
        bool validIcon = false, diffIcon = false;

        if(icon == 3) icon = 2; 
        if(icon == 1 || icon == 2 || icon == 11) diffIcon = true;
        if(icon == 4 || icon == 9 || icon == 10 || icon == 13 || icon == 50 || diffIcon) validIcon = true;

        if(validIcon) snprintf(buf, sizeof(buf), "/img/icons/big/%02d%s.jpg", icon, diffIcon ? (isDay ? "_d" : "_n") : "");
        else snprintf(buf, sizeof(buf), "/img/icons/big/loading.jpg");

        _showImg(0, 104, buf);
        _prevIcon = currIcon;
    }
}