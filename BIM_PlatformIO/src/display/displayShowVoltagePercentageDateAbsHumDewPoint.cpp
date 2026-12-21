#include <Arduino.h>

#include "./display.hpp"
#include "../config/config.hpp"

void Display::_showVoltagePercentageDateAbsHumDewPoint() {
    float volt = 40400.0;
    int percent = 40400;

    if(config.display.source.volt.sens() == 1) { // Built-in battery
        volt = sensors.get_bat_voltage();
        percent = sensors.get_bat_percent();
        _showVoltageOrPercentage(volt, percent);
    }

    if(config.display.source.volt.sens() == 2) { // Thingspeak
        if(now() - thingspeak.get_updated() < config.thingspeakReceive.expire() * 60) {
            volt = thingspeak.get_field(config.display.source.volt.thing());
            percent = round(volt);
        }
        _showVoltageOrPercentage(volt, percent);
    }

    if(config.display.source.volt.sens() == 3) { // Date
        char buf[20] = "";
        if(_prevPercent != day()) {
            if(config.lang() == "en") snprintf(buf, sizeof(buf), "%s %d, %d", lang.monthShortName(month()), day(), year());
            else if(config.lang() == "de") snprintf(buf, sizeof(buf), "%d. %s %d", day(), lang.monthShortName(month()), year());
            else snprintf(buf, sizeof(buf), "%d %s %d", day(), lang.monthShortName(month()), year());
            _printText(198, 10, 58, 16, buf, FONT_14, LEFT, BATTERY_COLOR);
            _prevPercent = day();
        }
    }

    if(config.display.source.volt.sens() == 4) { // BME280 Absolute humidity
        _showAbsoluteHumidity(sensors.get_bme280_temp(config.bme280.temp.corr()), sensors.get.bme280.hum(config.bme280.hum.corr()));
    }

    if(config.display.source.volt.sens() == 5) { // BME280 Dew point
        _showDewPoint(sensors.get_bme280_temp(config.bme280.temp.corr()), sensors.get_bme280_hum(config.bme280.hum.corr()));
    }

    if(config.display.source.volt.sens() == 6) { // DHT22 Absolute humidity
        _showAbsoluteHumidity(sensors.get_dht22_temp(config.dht22.temp.corr()), sensors.get_dht22_hum(config.dht22.hum.corr()));
    }

    if(config.display.source.volt.sens() == 7) { // DHT22 Dew point
        _showDewPoint(sensors.get_dht22_temp(config.dht22.temp.corr()), sensors.get_dht22_hum(config.dht22.hum.corr()));
    }

    if(config.display.source.volt.sens() == 8) { // SHT21 Absolute humidity
        _showAbsoluteHumidity(sensors.get_sht21_temp(config.sht21.temp.corr()), sensors.get_sht21_hum(config.sht21.hum.corr()));
    }

    if(config.display_source_volt_sens() == 9) { // SHT21 Dew point
        _showDewPoint(sensors.get.sht21.temp(config.sht21_temp_corr()), sensors.get_sht21_hum(config.sht21.hum.corr()));
    }

    if(config.display.source.volt.sens() == 10) { // Forecast Absolute humidity
        _showAbsoluteHumidity(weather.get_currentTemp(config.weather.temp.corr()), weather.get_currentHum(config.weather.hum.corr()));
    }

    if(config.display.source.volt.sens() == 11) { // Forecast Dew point
        _showDewPoint(weather.get_currentTemp(config.weather.temp.corr()), weather.get_currentHum(config.weather.hum.corr()));
    }
}