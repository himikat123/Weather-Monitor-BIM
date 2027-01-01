#include <Arduino.h>

#include "./display.hpp"

void Display::_showAntenna() {
    const char* ant = "ant_0";

    if(_isApMode) ant = "acpoint";
    else if(_rssi < 0) {
        if(_rssi >= -50) ant = "ant_4";
        else if(_rssi >= -75) ant = "ant_3";
        else if(_rssi >= -95) ant = "ant_2";
        else ant = "ant_1";
    }

    if(_prevAnt != ant || _forced) {
        char buf[24];
        snprintf(buf, sizeof(buf), "/img/ant/%s.jpg", ant);
        _showImg(292, 1, buf);
        _prevAnt = ant;
    }
}