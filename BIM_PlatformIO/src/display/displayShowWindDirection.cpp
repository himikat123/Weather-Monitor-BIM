#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"

void Display::_showWindDirection(int windDirection) {
    if(_prevWindDirection != windDirection) {
        if((windDirection >= 338 && windDirection < 360) || 
            (windDirection >= 0 && windDirection < 22)
        ) _showImg(133, 143, "/img/wind/n.jpg");
        else if(windDirection >= 22 && windDirection < 67) _showImg(133, 143, "/img/wind/ne.jpg");
        else if(windDirection >= 67 && windDirection < 112) _showImg(133, 143, "/img/wind/e.jpg");
        else if(windDirection >= 112 && windDirection < 157) _showImg(133, 143, "/img/wind/se.jpg");
        else if(windDirection >= 157 && windDirection < 202) _showImg(133, 143, "/img/wind/s.jpg");
        else if(windDirection >= 202 && windDirection < 247) _showImg(133, 143, "/img/wind/sw.jpg");
        else if(windDirection >= 247 && windDirection < 292) _showImg(133, 143, "/img/wind/w.jpg");
        else if(windDirection >= 292 && windDirection < 338) _showImg(133, 143, "/img/wind/nw.jpg");
        else tft.fillRect(133, 143, 16, 16, BG_COLOR);

        _prevWindDirection = windDirection;
    }
}