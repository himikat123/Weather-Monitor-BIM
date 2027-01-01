#include "agregateLcdData.hpp"

#include "../../languages/languages.hpp"
#include "../../config/config.hpp"
#include "../../state/state.hpp"
#include "../../validation/validate.hpp"
#include "../../cloud/thingspeak/thingspeak.hpp"

String AgregateLcdData::_voltageBattery() {
    String value = "--";
    switch(config.display.source.volt.thingType()) {
        case BAT_VOLT: { /* battery voltage */
            float volt = state.battery.volt;
            if(validate.batVolt(volt)) value = String(round(volt * 100) / 100) + lang.v();
        }; break;
        case BAT_PERCENT: { /* battery percentage */
            float prc = state.battery.percent;
            if(validate.batPercent(prc)) value = String(prc, 0) + "%";
        }; break;
        default: ; break;
    }

    return value;
}