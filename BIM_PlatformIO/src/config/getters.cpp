#include "./config.hpp"

String Config::lang() {
    if(String(_lang) == "") return "en";
    return String(_lang);
}

uint8_t Config::units_pres() {
    return _units_pres ? 1 : 0;
}