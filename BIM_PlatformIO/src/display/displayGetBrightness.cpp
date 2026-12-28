#include <Arduino.h>
#include <TimeLib.h> // v1.6.1 https://playground.arduino.cc/Code/Time/

#include "./display.hpp"
#include "../config/config.hpp"
#include "../weather/weather.hpp"
#include "../sensors/sensors.hpp"
#include "../validation/validate.hpp"
#include "../globals.hpp"

#define LIGHT_FILTER_SIZE 10

unsigned int Display::_getBrightness() {
    static float lightFilter[LIGHT_FILTER_SIZE] = { 0 };
    static uint8_t lightFilterIndex = 0;
    static bool filterInitialized = false;

    switch(config.display.brightness.method()) {
        /* By sunrise and sunset */
        case 0:
            return weather.get_isDay() 
                ? config.display.brightness.day() 
                : config.display.brightness.night();

        /* By ambient light sensor */
        case 1: {
            float bright = 0.0f;
            uint8_t sensType = config.display.lightSensor.type();

            if(sensType == 0) {
                bright = validate.volt(sensors.get_analog_voltage()) 
                    ? sensors.get_analog_voltage() * 30.0f 
                    : 20.0f;
            }
            else if(sensType == 1) {
                bright = validate.light(sensors.get_max44009_light()) 
                    ? sensors.get_max44009_light() 
                    : 20.0f;
            }
            else if(sensType == 2) {
                bright = validate.light(sensors.get_bh1750_light()) 
                    ? sensors.get_bh1750_light() 
                    : 20.0f;
            }

            bright *= (float)config.display.lightSensor.sensitivity() / 20.0f;
            if(bright < 1.0f) bright = 1.0f;
            if(bright > 100.0f) bright = 100.0f;

            if(!filterInitialized) {
                for(uint8_t i=0; i<LIGHT_FILTER_SIZE; i++) {
                    lightFilter[i] = bright;
                }
                filterInitialized = true;
            }
            else {
                lightFilter[lightFilterIndex] = bright;
                lightFilterIndex = (lightFilterIndex + 1) % LIGHT_FILTER_SIZE;
            }

            float smoothLight = 0.0f;
            for(uint8_t i=0; i<LIGHT_FILTER_SIZE; i++) {
                smoothLight += lightFilter[i];
            }
            smoothLight /= LIGHT_FILTER_SIZE;

            return (unsigned int)round(smoothLight);
        }

        /* By user defined time */
        case 2: {
            unsigned int morning = config.display.dayTime(HOUR) * 60 + config.display.dayTime(MINUTE);
            unsigned int evening = config.display.nightTime(HOUR) * 60 + config.display.nightTime(MINUTE);
            unsigned int cur_time = (unsigned int)hour() * 60 + minute();

            if(morning < evening) {
                if(morning <= cur_time && cur_time < evening) return config.display.brightness.day();
            }
            else {
                if(cur_time >= morning || cur_time < evening) return config.display.brightness.day();
            }
            return config.display.brightness.night();
        }

        /* Constant brightness */
        case 3:
            return config.display.brightness.day();

        default:
            return 50;
    }
}