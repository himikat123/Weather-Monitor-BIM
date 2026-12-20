#include <Arduino.h>
#include "./config.hpp"

void Config::set_lang(String lng) {
    lng.toCharArray(_lang, 3);
}