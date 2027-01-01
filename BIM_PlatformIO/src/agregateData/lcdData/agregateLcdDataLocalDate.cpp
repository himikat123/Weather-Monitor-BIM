#include <TimeLib.h>
#include "./agregateLcdData.hpp"

#include "../../config/config.hpp"
#include "../../languages/languages.hpp"

String AgregateLcdData::_localDate() {
    char buf[12];

    if(config.lang() == "en") snprintf(buf, sizeof(buf), "%02d/%02d/%d", month(), day(), year());
    else if(config.lang() == "es") snprintf(buf, sizeof(buf), "%02d/%02d/%d", day(), month(), year());
    else snprintf(buf, sizeof(buf), "%02d.%02d.%d", day(), month(), year());

    return String(buf);
}