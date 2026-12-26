#include "./comfort.hpp"

#include "../agregateData/comfortData/agregateComfortData.hpp"
#include "../validation/validate.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"

/**
 * Calculate comfort level 
 */
void Comfort::calculate() {
    _temp = agregateComfortData.temp();
    _hum = agregateComfortData.hum();

    if(validate.temp(_temp)) {
        if(_temp < config.comfort.temp.min()) _heater = true;
        if(_temp > config.comfort.temp.min()) _heater = false;

        if(_temp > config.comfort.temp.max()) _cooler = true;
        if(_temp < config.comfort.temp.max()) _cooler = false;

        if(!_heater and !_cooler) _tempLevel = TEMP_COMFORTABLE;
        if(_heater and !_cooler) _tempLevel = TEMP_TOO_COLD;
        if(!_heater and _cooler) _tempLevel = TEMP_TOO_HOT;
    }
    else {
        _heater = false;
        _cooler = false;
        _tempLevel = TEMP_UNDEFINED;
    }

    if(validate.hum(_hum)) {
        if(_hum < config.comfort.hum.min()) _humidifier = true;
        if(_hum > config.comfort.hum.min()) _humidifier = false;

        if(_hum > config.comfort.hum.max()) _dehumidifier = true;
        if(_hum < config.comfort.hum.max()) _dehumidifier = false;

        if(!_humidifier and !_dehumidifier) _humLevel = HUM_COMFORTABLE;
        if(_humidifier and !_dehumidifier) _humLevel = HUM_TOO_DRY;
        if(!_humidifier and _dehumidifier) _humLevel = HUM_TOO_HUMID;
    }
    else {
        _humidifier = false;
        _dehumidifier = false;
        _humLevel = HUM_UNDEFINED;
    }

    state.comfort = COMFORTABLE;
    if(_tempLevel == TEMP_UNDEFINED && _humLevel == HUM_UNDEFINED) state.comfort = UNDEFINED;
    if(_tempLevel == TEMP_TOO_HOT && _humLevel < HUM_TOO_HUMID) state.comfort = HOT;
    if(_tempLevel == TEMP_TOO_COLD && _humLevel < HUM_TOO_HUMID) state.comfort = COLD;
    if(_tempLevel < TEMP_TOO_HOT && _humLevel == HUM_TOO_HUMID) state.comfort = HUMID;
    if(_tempLevel < TEMP_TOO_HOT && _humLevel == HUM_TOO_DRY) state.comfort = DRY;
    if(_tempLevel == TEMP_TOO_HOT && _humLevel == HUM_TOO_HUMID) state.comfort = HOT_HUMID;
    if(_tempLevel == TEMP_TOO_HOT && _humLevel == HUM_TOO_DRY) state.comfort = HOT_DRY;
    if(_tempLevel == TEMP_TOO_COLD && _humLevel == HUM_TOO_HUMID) state.comfort = COLD_HUMID;
    if(_tempLevel == TEMP_TOO_COLD && _humLevel == HUM_TOO_DRY) state.comfort = COLD_DRY;
}