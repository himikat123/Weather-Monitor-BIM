#include "./config.hpp"

String Config::lang() {
    return (_lang[0] == '\0') ? "en" : String(_lang);
}

uint8_t Config::units_pres() {
    return _units_pres ? 1 : 0;
}