#pragma once

#include "./brightness.hpp"
#include "./lightSensor.hpp"
#include "./source.hpp"
#include "../../../globals.hpp"

class Config;

struct DisplayStruct {
    private:
        char _dayTime[DISPLAYS][6] = {"07:00", "07:00"}; // Time to switch to day mode
        char _nightTime[DISPLAYS][6] = {"21:00", "21:00"}; // Time to switch to night mode
        friend class Config;

    public:
        BrightnessStruct brightness;
        LightSensorStruct lightSensor;
        SourceStruct source;
        const unsigned int dayTime(unsigned int num, bool level) const { if(num >= DISPLAYS) return 0; return getTime(level, _dayTime[num]); }
        const unsigned int nightTime(unsigned int num, bool level) const { if(num >= DISPLAYS) return 0; return getTime(level, _nightTime[num]); }
};