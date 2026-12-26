#pragma once
#include <Arduino.h>

class AgregateLcdData {
    public:
        static constexpr int WEATHER_TEMP_IN       = 1;
        static constexpr int THING_TEMP_IN         = 2;
        static constexpr int BME280_TEMP_IN        = 3;
        static constexpr int BMP180_TEMP_IN        = 4;
        static constexpr int SHT21_TEMP_IN         = 5;
        static constexpr int DHT22_TEMP_IN         = 6;
        static constexpr int DS18B20_TEMP_IN       = 7;

        static constexpr int WEATHER_TEMP_OUT      = 1;
        static constexpr int THING_TEMP_OUT        = 2;
        static constexpr int BME280_TEMP_OUT       = 3;
        static constexpr int BMP180_TEMP_OUT       = 4;
        static constexpr int SHT21_TEMP_OUT        = 5;
        static constexpr int DHT22_TEMP_OUT        = 6;
        static constexpr int DS18B20_TEMP_OUT      = 7;

        static constexpr int WEATHER_HUM_IN        = 1;
        static constexpr int THING_HUM_IN          = 2;
        static constexpr int BME280_HUM_IN         = 3;
        static constexpr int SHT21_HUM_IN          = 4;
        static constexpr int DHT22_HUM_IN          = 5;
 
        static constexpr int WEATHER_HUM_OUT       = 1;
        static constexpr int THING_HUM_OUT         = 2;
        static constexpr int BME280_HUM_OUT        = 3;
        static constexpr int SHT21_HUM_OUT         = 4;
        static constexpr int DHT22_HUM_OUT         = 5;
 
        static constexpr int WEATHER_PRES_OUT      = 1;
        static constexpr int THING_PRES_OUT        = 2;
        static constexpr int BME280_PRES_OUT       = 3;
        static constexpr int BMP180_PRES_OUT       = 4;

        static constexpr int BUILT_IN_BATTERY      = 1;
        static constexpr int THING_VOLT            = 2;
        static constexpr int DATE                  = 3;
        static constexpr int BME280_ABS_HUM        = 4;
        static constexpr int BME280_DEW_POINT      = 5;
        static constexpr int DHT22_ABS_HUM         = 6;
        static constexpr int DHT22_DEW_POINT       = 7;
        static constexpr int SHT21_ABS_HUM         = 8;
        static constexpr int SHT21_DEW_POINT       = 9;
        static constexpr int WEATHER_ABS_HUM       = 10;
        static constexpr int WEATHER_DEW_POINT     = 11;
 
        static constexpr int BAT_VOLT              = 0;
        static constexpr int BAT_PERCENT           = 1;
 
        static constexpr int THING_BAT_SYMB        = 2;

        float tempIn();
        float tempOut();
        float humIn();
        float humOut();
        float presOut();
        String voltage();
        int batteryLevel();
        String comfort();

    private:
        String _voltageThingspeak();
        String _absoluteHum(float temp, float hum);
        String _dewPoint(float temp, float hum);
        String _localDate();
};