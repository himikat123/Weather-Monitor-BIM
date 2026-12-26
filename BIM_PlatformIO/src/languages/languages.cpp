#include <Arduino.h>

#include "./languages.hpp"
#include "../config/config.hpp"
#include "./translates/comfort.hpp"
#include "./translates/monthShortName.hpp"
#include "./translates/weekdayShortName.hpp"
#include "./translates/weatherDescription.hpp"
#include "./translates/units.hpp"

uint8_t Lang::_lang() {
    if(config.lang() == "de") return 1;
    if(config.lang() == "ru") return 2;
    if(config.lang() == "pl") return 3;
    if(config.lang() == "ua") return 4;
    if(config.lang() == "bg") return 5;
    if(config.lang() == "es") return 6;
    return 0;
}

const char* Lang::_readProgmem(const char* str) {
    static char bufs[2][48];
    static uint8_t idx = 0;
    idx = (idx + 1) & 1;

    strncpy_P(bufs[idx], str, sizeof(bufs[idx]) - 1);
    bufs[idx][sizeof(bufs[idx]) - 1] = '\0';
    return bufs[idx];
}

const char* Lang::monthShortName(uint8_t num) {
    if(num < 1 || num > 12) return _readProgmem(unknownTxt);
    return _readProgmem(monthShortNameTxt[num - 1][_lang()]);
}

const char* Lang::weekdayShortName(uint8_t num) {
    if(num < 1 || num > 7) return _readProgmem(unknownTxt);
    return _readProgmem(weekdayShortNameTxt[num - 1][_lang()]);
}

const char* Lang::comfort(unsigned int level) {
    if(level < 1 || level > 9) return _readProgmem(unknownTxt);
    return _readProgmem(comfortTxt[level - 1][_lang()]);
}

const char* Lang::weatherDescription(unsigned int level) {
    if(level > 15) return _readProgmem(unknownTxt);
    return _readProgmem(weatherDescriptionTxt[level][_lang()]);
}

const char* Lang::mm() {
    return _readProgmem(mmTxt[_lang()]);
}

const char* Lang::hpa() {
    return _readProgmem(hpaTxt[_lang()]);
}

const char* Lang::ms() {
    return _readProgmem(msTxt[_lang()]);
}

const char* Lang::gpm() {
    return _readProgmem(gpmTxt[_lang()]);
}

const char* Lang::v() {
    return _readProgmem(vTxt[_lang()]);
}