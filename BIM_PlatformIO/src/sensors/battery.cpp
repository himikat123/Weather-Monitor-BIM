#include <Arduino.h>

#include "./sensors.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"
#include "../pinout.hpp"

void Sensors::_BatteryRead() {
    float k = config.batK();
    int adc = analogRead(PHOTORESISTOR_PIN);
    float v = (k > 0.0f) ? ((float)adc / (300.0 - k)) : 0.0f;

    state.battery.adc = adc;
    state.battery.volt = v;

    const float UMIN = 3.75;
    const float UMAX = 3.90;
    float percent = (v - UMIN) * 100.0 / (UMAX - UMIN); 
    if(percent < 0.0) percent = 0.0;
    if(percent > 100.0) percent = 100.0;
    state.battery.percent = (uint8_t)round(percent);

    int lvl = round(state.battery.percent / 25.0f);
    if(lvl < 1) lvl = 1;
    if(lvl > 4) lvl = 4;
    state.battery.level = lvl;

    state.battery.updated = true;
}