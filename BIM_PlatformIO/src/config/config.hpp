#pragma once

#include <Arduino.h> 
#include "FS.h"
#include <LittleFS.h>
#include <ArduinoJson.h> // v7.0.3 https://arduinojson.org/?utm_source=meta&utm_medium=library.properties

#include "structures/comfort.hpp"
#include "structures/network.hpp"
#include "structures/accessPoint.hpp"
#include "structures/weather.hpp"
#include "structures/clock.hpp"
#include "structures/display/display.hpp"
#include "structures/sensors.hpp"
#include "structures/cloud/cloud.hpp"
#include "structures/account.hpp"

class Config {
    private:
        Config() {}

        char _lang[3] = "en";
        uint8_t _units_pres = 0;
        uint16_t _sleep = 0;
	    float _batK = 128.0;

        template <size_t N>
        inline void _copy(JsonVariant from, char (&to)[N]) {
            strlcpy(to, from | (const char*)to, N);
        }

        template <typename T>
        inline void _copy(JsonVariant from, T& to) {
            to = from | to;
        }

        inline void _copy(JsonVariant from, bool& to) {
            to = from | to;
        }

    public:
        static Config& getInstance() {
            static Config instance;
            return instance;
        }

        Config(const Config&) = delete;
        void operator=(const Config&) = delete;

        String lang();
        uint8_t units_pres();
        uint16_t sleep();
	    float batK();

        void readConfig(void);
        void set_lang(const String& lng);

        ComfortStruct comfort;
        NetworkStruct network;
        AccessPointStruct accessPoint;
        WeatherStruct weather;
        ClockStruct clock;
        DisplayStruct display;
        SensorsStruct sensors;
        CloudStruct cloud;
        AccountStruct account;
};

inline Config& config = Config::getInstance();