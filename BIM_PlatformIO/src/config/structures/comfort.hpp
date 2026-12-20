#pragma once
#include <Arduino.h>

class Config;

struct ComfortStruct {
    struct TempHum {
        private:
            unsigned int _source = 0;
            unsigned int _thing = 0;
            float _min = 0.0;
            float _max = 0.0;
            friend class Config;

        public:
            unsigned int source() const { return _source; }
            unsigned int thing() const { return _thing; }
            float min() const { return _min; }
            float max() const { return _max; }
    };

    public:
        TempHum temp;
        TempHum hum;
};