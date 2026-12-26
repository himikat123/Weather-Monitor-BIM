#include "./sensors.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"
#include "../pinout.hpp"

void Sensors::_DHT22Init(void) {
    dht.setup(DHT22_PIN, DHTesp::DHT22);
    dht.getTempAndHumidity();
    if(dht.getStatus() == 0) _dht22_det = true;
}

void Sensors::_DHT22Read(void) {
    if(_dht22_det) {
        TempAndHumidity data = dht.getTempAndHumidity();
        if(!isnan(data.temperature) && !isnan(data.humidity)) {
            state.dht22.temp = data.temperature;
            state.dht22.hum = data.humidity;
            state.dht22.updated = true;
        } else {
            state.dht22.temp = 40400.0;
            state.dht22.hum = 40400.0;
        }
    }
    else {
        state.dht22.temp = 40400.0;
        state.dht22.hum = 40400.0;
    }
}

float Sensors::get_dht22_temp() {
    return state.dht22.temp + config.sensors.dht22.tempCorr();
}

float Sensors::get_dht22_hum() {
    return state.dht22.hum + config.sensors.dht22.humCorr();
}