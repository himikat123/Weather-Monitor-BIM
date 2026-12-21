#include <Arduino.h>

#include <ESP8266WiFi.h>

#include "./display.hpp"

void Display::_showAntenna() {
    if(global.apMode) {
        if(_prevApMode != global.apMode) {
            _showImg(292, 1, "/img/ant/acpoint.jpg");
            _prevApMode = global.apMode;
        }
    }
    else if(!global.net_connected) {
        if(_prevNetConnected != global.net_connected) {
            _showImg(292, 1, "/img/ant/ant_0.jpg");
            _prevNetConnected = global.net_connected;
        }
    }
    else {
        _prevNetConnected = true;
        int ant = 0;
        int rssi = WiFi.RSSI();
        if(rssi > -51) ant = 4;
        if(rssi < -50 && rssi > -76) ant = 3;
        if(rssi < -75 && rssi > -96) ant = 2;
        if(rssi < -95) ant = 1;
        if(rssi >= 0) ant = 0;
        if(_prevAnt != ant) {
            char buf[20] = "";
            sprintf(buf, "/img/ant/ant_%d.jpg", ant);
            _showImg(292, 1, buf);
            _prevAnt = ant;
        }
    }
}