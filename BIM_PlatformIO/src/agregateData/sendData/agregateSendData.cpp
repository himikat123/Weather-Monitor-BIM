#include <Arduino.h>
#include "agregateSendData.hpp"

#include "../../validation/validate.hpp"
#include "../../globals.hpp"
#include "../../config/config.hpp"
#include "../../sensors/sensors.hpp"
#include "../../weather/weather.hpp"
#include "../../cloud/thingspeak/thingspeak.hpp"

float AgregateSendData::sendingData(uint8_t field, uint8_t type) {
    float data = UNDEFINED_FLOAT;
    switch(field) {
        case WEATHER_SOURCE: { // Weather
            float t = weather.get_currentTemp();
            float h = weather.get_currentHum();
            float p = weather.get_currentPres();
            float ws = weather.get_currentWindSpeed();
            int wd = weather.get_currentWindDir();
            float ah = sensors.absoluteHum(t, h);
            float dp = sensors.dewPoint(t, h);
            if(type == WEATHER_TEMP and validate.temp(t)) data = t;
            if(type == WEATHER_HUM and validate.hum(h)) data = h;
            if(type == WEATHER_PRES and validate.presANY(p)) data = p;
            if(type == WEATHER_WIND_SPEED and validate.windSpeed(ws)) data = ws;
            if(type == WEATHER_WIND_DIR and validate.windDir(wd)) data = wd;
            if(type == WEATHER_ABS_HUM and validate.absoluteHum(ah)) data = ah;
            if(type == WEATHER_DEW_POINT and validate.dewPoint(dp, t)) data = dp;
        }; break;
        case BME280_SOURCE: { // BME280
            float t = sensors.get_bme280_temp();
            float h = sensors.get_bme280_hum();
            float p = sensors.get_bme280_pres();
            float ah = sensors.absoluteHum(t, h);
            float dp = sensors.dewPoint(t, h);
            if(type == BME280_TEMP and validate.temp(t)) data = t;
            if(type == BME280_HUM and validate.hum(h)) data = h;
            if(type == BME280_PRES and validate.presANY(p)) data = p;
            if(type == BME280_ABS_HUM and validate.absoluteHum(ah)) data = ah;
            if(type == BME280_DEW_POINT and validate.dewPoint(dp, t)) data = dp;
        }; break;
        case BMP180_SOURCE: { // BMP180
            float t = sensors.get_bmp180_temp();
            float p = sensors.get_bmp180_pres();
            if(type == BMP180_TEMP and validate.temp(t)) data = t;
            if(type == BMP180_PRES and validate.presANY(p)) data = p;
        }; break;
        case SHT21_SOURCE: { // SHT21
            float t = sensors.get_sht21_temp();
            float h = sensors.get_sht21_hum();
            float ah = sensors.absoluteHum(t, h);
            float dp = sensors.dewPoint(t, h);
            if(type == SHT21_TEMP and validate.temp(t)) data = t;
            if(type == SHT21_HUM and validate.hum(h)) data = h;
            if(type == SHT21_ABS_HUM and validate.absoluteHum(ah)) data = ah;
            if(type == SHT21_DEW_POINT and validate.dewPoint(dp, t)) data = dp;
        }; break;
        case DHT22_SOURCE: { // DHT22
            float t = sensors.get_dht22_temp();
            float h = sensors.get_dht22_hum();
            float ah = sensors.absoluteHum(t, h);
            float dp = sensors.dewPoint(t, h);
            if(type == DHT22_TEMP and validate.temp(t)) data = t;
            if(type == DHT22_HUM and validate.hum(h)) data = h;
            if(type == DHT22_ABS_HUM and validate.absoluteHum(ah)) data = ah;
            if(type == DHT22_DEW_POINT and validate.dewPoint(dp, t)) data = dp;
        }; break;
        case DS18B20_SOURCE: { // DS18B20
            float t = sensors.get_ds18b20_temp();
            if(validate.temp(t)) data = t;
        }; break;
        case MAX44009_SOURCE: { // MAX44009
            float l = sensors.get_max44009_light();
            if(validate.light(l)) data = l;
        }; break;
        case BH1750_SOURCE: { // BH1750
            float l = sensors.get_bh1750_light();
            if(validate.light(l)) data = l;
        }; break;
        case ANALOG_SOURCE: { // Ananlog input
            float a = sensors.get_analog_voltage();
            if(validate.volt(a)) data = a;
        }; break;
        // case ESP8266_RUNTIME: { // Runtime
        //     data = millis();
        // }; break;
        default: ; break; 
    }

    return data;
}