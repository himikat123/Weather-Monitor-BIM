#pragma once

#include <Arduino.h>
#include <ArduinoJson.h> // v7.0.3 https://arduinojson.org/?utm_source=meta&utm_medium=library.properties
#include "./network.hpp"
#include "./bme280.hpp"
#include "./bmp180.hpp"
#include "./sht21.hpp"
#include "./ds18b20.hpp"
#include "./max44009.hpp"
#include "./bh1750.hpp"
#include "./analog.hpp"
#include "./battery.hpp"
#include "./thingspeak.hpp"
#include "./weather.hpp"
#include "./fs.hpp"

struct State {
    private:
        State() {}

    public:
        static State& getInstance() {
            static State instance;
            return instance;
        }

        State(const State&) = delete;
        void operator=(const State&) = delete;

        bool clockSynchronized = false; // Is the time synchronized with the ntp server?
        bool clockSynchronize = false; // Should the display RTC be updated?
        bool net_connected = false; // Is the device connected to the network?
        bool reduc = false; // Display brightness reduction flag
        bool apMode = false; // Access point mode
        unsigned int comfort = 0; // Comfort level code: 1-Comfortable, 2-Hot, 3-Cold, 4-Humid, 5-Dry, 6-Hot & Humid, 7-Hot & Dry, 8-Cold & Humid, 9-Cold & Dry
        double secretCode = ESP.random();
        bool debugWether = false;

        NetworkState network;
        BME280State bme280;
        BMP180State bmp180;
        SHT21State sht21;
        DS18B20State ds18b20;
        MAX44009State max44009;
        BH1750State bh1750;
        AnalogState analog;
        BatteryState battery;
        ThingState thing;
        WeatherState weather;
        FilesystemState filesystem;

        void toJson(JsonDocument& doc) const {
            JsonObject root = doc.to<JsonObject>();

            network.toJson(root);
            bme280.toJson(root);
            bmp180.toJson(root);
            sht21.toJson(root);
            ds18b20.toJson(root);
            max44009.toJson(root);
            bh1750.toJson(root);
            analog.toJson(root);
            battery.toJson(root);
            thing.toJson(root);
            weather.toJson(root);
            filesystem.toJson(root);
        }
};

inline State& state = State::getInstance();