#pragma once
#include <Arduino.h>

class Lang {
    private:
        Lang() {}

        uint8_t _lang();
        const char* _readProgmem(const char* str);

    public:
        static Lang& getInstance() {
            static Lang instance;
            return instance;
        }

        Lang(const Lang&) = delete;
        void operator=(const Lang&) = delete;

        const char* monthShortName(uint8_t num);
        const char* weekdayShortName(uint8_t num);
        const char* comfort(unsigned int level);
        const char* weatherDescription(unsigned int level);
        const char* mm();
        const char* hpa();
        const char* ms();
        const char* gpm();
        const char* v();
};

inline Lang& lang = Lang::getInstance();