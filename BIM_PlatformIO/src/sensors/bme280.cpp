#include <Adafruit_BME280.h> // v2.2.4 https://github.com/adafruit/Adafruit_BME280_Library

#include "./sensors.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"

/**
 * Initialize BME280 sensor
 */
void Sensors::_BME280Init(void) {
    _bme280_det = bme.begin(0x76, &Wire);
    if(!_bme280_det) _bme280_det = bme.begin(0x77, &Wire);
}

/**
 * Read data from BME280 sensor
 */
void Sensors::_BME280Read(void) {
    if(_bme280_det) {
        float t = bme.readTemperature();
        float h = bme.readHumidity();
        float p = bme.readPressure() / 100.0F;

        if(!isnan(t) && !isnan(h) && !isnan(p)) {
            state.bme280.temp = t;
            state.bme280.hum = h;
            state.bme280.pres = p;
            state.bme280.updated = true;
            return;
        }
    }
    state.bme280.temp = 40400.0;
    state.bme280.hum = 40400.0;
    state.bme280.pres = 40400.0;
}

float Sensors::get_bme280_temp() {
    return state.bme280.temp + config.sensors.bme280.tempCorr();
}

float Sensors::get_bme280_hum() {
    return state.bme280.hum + config.sensors.bme280.humCorr();
}

float Sensors::get_bme280_pres() {
    return (config.units_pres() == HPA 
        ? state.bme280.pres 
        : toMmHg(state.bme280.pres)
    ) + config.sensors.bme280.presCorr();
}