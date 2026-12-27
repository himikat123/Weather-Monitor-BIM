#pragma once

class AgregateComfortData {
    private:
        static constexpr int WEATHER_TEMP = 1;
        static constexpr int THING_TEMP   = 2;
        static constexpr int BME280_TEMP  = 3;
        static constexpr int BMP180_TEMP  = 4;
        static constexpr int SHT21_TEMP   = 5;
        static constexpr int DHT22_TEMP   = 6;
        static constexpr int DS18B20_TEMP = 7;

        static constexpr int WEATHER_HUM  = 1;
        static constexpr int THING_HUM    = 2;
        static constexpr int BME280_HUM   = 3;
        static constexpr int SHT21_HUM    = 4;
        static constexpr int DHT22_HUM    = 5;

    public:
        float temp();
        float hum();
};