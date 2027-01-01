#include "agregateLcdData.hpp"

#include "../../state/state.hpp"
#include "../../config/config.hpp"
#include "../../cloud/thingspeak/thingspeak.hpp"

int AgregateLcdData::batteryLevel() {
    int level = -1;
    if(config.display.source.bat.sens() == BUILT_IN_BAT_SYMB ) { // battery symbol from built in battery
        level = state.battery.level;
    }
    else if(config.display.source.bat.sens() == THING_BAT_SYMB) { // battery symbol from thingspeak
        if(thingspeak.dataRelevance()) {
            level = thingspeak.get_field(config.display.source.bat.thing());
            if(level > 4) level = 4;
        }
    }
    return level;
}