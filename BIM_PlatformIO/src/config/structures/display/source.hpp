#pragma once

#include "../../../globals.hpp"

class Config;

struct SourceStruct {
    struct BaseSensor {
        private:
            unsigned int _sens = 0;
            unsigned int _thing = 0;
            friend class Config;

        public:
            const unsigned int sens() const { return _sens; }
            const unsigned int thing() const { if(_thing >= THNG_FIELDS) return 0; return _thing; }
    };

    struct VoltSensor : public BaseSensor {
        private:
            unsigned int _thingType = 0;
            friend class Config;

        public:
            const unsigned int thingType() const { return _thingType; }
    };

    private:
        unsigned int _descr = 0; // Additional description data source: 0-Nothing, 1-Comfort level, 2-Sequence
        friend class Config;

    public:
        BaseSensor bat;
        BaseSensor humOut;
        BaseSensor humIn;
        BaseSensor presOut;
        BaseSensor tempOut;
        BaseSensor tempIn;
        VoltSensor volt;
        const unsigned int descr() const { if(_descr > 2) return 0; return _descr; }
};