#include <Arduino.h>
#include <ESP8266HTTPClient.h>
#include <TimeLib.h>
#include "./thingspeak.hpp"

#include "../../config/config.hpp"
#include "../../state/state.hpp"

/**
 * check if data is not expired
 */
bool Thingspeak::dataRelevance() {
    return (now() - state.thing.time) < (config.cloud.thingspeakReceive.expire() * 60);
}

/**
 * Get data from a field
 * @param field number
 * @return field data or obviously erroneous value
 */
float Thingspeak::get_field(unsigned int num) {
    if(num > 7) return -40400.0;
    return state.thing.data[num];
}

/**
 * Get timestamp of last update
 * @return timestamp
 */
time_t Thingspeak::get_updated() {
    return state.thing.time;
}