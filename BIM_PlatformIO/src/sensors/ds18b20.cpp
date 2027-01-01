#include <OneWire.h> // v2.3.7 https://github.com/PaulStoffregen/OneWire
#include <DallasTemperature.h> // v3.9.0 https://github.com/milesburton/Arduino-Temperature-Control-Library

#include "./sensors.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"

/**
 * Initialize DS18B20 sensor
 */
void Sensors::_DS18B20Init(void) {
    term.begin();
    term.setWaitForConversion(false); 

    _ds18b20_det = (term.getDeviceCount() > 0);
    if(_ds18b20_det) {
        term.getAddress(thermometer, 0);
        term.setResolution(thermometer, DS18B20_RESOLUTION);
        term.requestTemperatures(); 
    }
}

/**
 * Read data from DS18B20 sensor
 */
void Sensors::_DS18B20Read(void) {
    if(_ds18b20_det) {
        float t = term.getTempC(thermometer);
        if(t != DEVICE_DISCONNECTED_C && !isnan(t)) {
            state.ds18b20.temp = t;
            state.ds18b20.updated = true;
        } 
        else state.ds18b20.temp = 40400.0;
        term.requestTemperatures();
    }
    else state.ds18b20.temp = 40400.0;
}

float Sensors::get_ds18b20_temp() {
    return state.ds18b20.temp + config.sensors.ds18b20.tempCorr();
}