#include <Arduino.h>
#include "./sensors.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"
#include "../pinout.hpp"

void Sensors::_AnalogRead(void) {
    state.analog.volt = (float)analogRead(PHOTORESISTOR_PIN) / 1241.0F;
    state.analog.updated = true;
}

float Sensors::get_analog_voltage() {
    return state.analog.volt + config.sensors.analog.voltageCorr();
}
