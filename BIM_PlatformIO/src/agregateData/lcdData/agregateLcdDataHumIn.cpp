#include "agregateLcdData.hpp"

#include "../../globals.hpp"
#include "../../config/config.hpp"
#include "../../sensors/sensors.hpp"
#include "../../weather/weather.hpp"
#include "../../cloud/thingspeak/thingspeak.hpp"

float AgregateLcdData::humIn() {
    float hum = UNDEFINED_FLOAT;
    switch(config.display.source.humIn.sens()) {
        case WEATHER_HUM_IN: { /* humudity from weather forecast */
            hum = weather.get_currentHum();
        }; break;
        case THING_HUM_IN: { /* humidity from thingspeak */
            if(thingspeak.dataRelevance()) 
                hum = thingspeak.get_field(config.display.source.humIn.thing());
        }; break;
        case BME280_HUM_IN: { /* humidity from BME280 */
            hum = sensors.get_bme280_hum();
        }; break;
        case SHT21_HUM_IN: { /* humidity from SHT21 */
            hum = sensors.get_sht21_hum();
        }; break;
        case DHT22_HUM_IN: { /* humidity from DHT22 */
            hum = sensors.get_dht22_hum();
        }; break;
        default: ; break;
    }
    return hum;
}