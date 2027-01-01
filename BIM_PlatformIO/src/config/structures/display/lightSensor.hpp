#pragma once

class Config;

struct LightSensorStruct {
    private:
        unsigned int _type = 1; // Sensor type for brightness adjust: 0-Analog input, 1-MAX44009, 2-BH1750
        unsigned int _sensitivity = 50; // Ambient light sensor sensibility 1...100
        friend class Config;

    public:
        const unsigned int type() const { if(_type > 2) return 0; return _type; }
        const unsigned int sensitivity() const { if(_sensitivity < 1 or _sensitivity > 100) return 50; return _sensitivity; }
        void setSensitivity(int snstv) { if(snstv >= 1 and snstv <= 200) _sensitivity = snstv; }
};