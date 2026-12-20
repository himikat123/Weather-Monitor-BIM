#pragma once

#include "./brightness.hpp"
#include "./lightSensor.hpp"
#include "./source.hpp"
#include "../../../globals.hpp"

class Config;

struct DisplayStruct {
    private:
        char _dayTime[6] = "07:00"; // Time to switch to day mode
        char _nightTime[6] = "21:00"; // Time to switch to night mode
        friend class Config;

    public:
        BrightnessStruct brightness;
        LightSensorStruct lightSensor;
        SourceStruct source;
        const unsigned int dayTime(unsigned int num, bool level) const { return getTime(level, _dayTime); }
        const unsigned int nightTime(unsigned int num, bool level) const { return getTime(level, _nightTime); }
};