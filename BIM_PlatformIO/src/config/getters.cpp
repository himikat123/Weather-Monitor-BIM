#include "./config.hpp"

String Config::lang() {
    return (_lang[0] == '\0') ? "en" : String(_lang);
}

uint8_t Config::units_pres() {
    return _units_pres ? 1 : 0;
}

uint16_t Config::sleep() {
    return (_sleep < 1000) ? _sleep : 0;
}

float Config::batK() {
    return (_batK >= 10.0 && _batK < 250.0) ? _batK : 128.0;
}