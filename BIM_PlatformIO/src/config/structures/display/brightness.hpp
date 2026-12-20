#pragma once

class Config;

struct BrightnessStruct {
    private:
        unsigned int _method = 3; // Display brightness adjustment method: 0-Auto, 1-By light sensor, 2-By time, 3-Constant
        unsigned int _day = 1; // Day mode brightness 1...100
        unsigned int _night = 1; // Night mode brightness 1...100
        friend class Config;

    public:
        const unsigned int method() const { return _method; }
        const unsigned int day() const { return _day; }
        const unsigned int night() const { return _night; }
        void setBright(int bright) { if(bright >= 0 and bright <= 255) { _day = bright; _night = bright; } }
};