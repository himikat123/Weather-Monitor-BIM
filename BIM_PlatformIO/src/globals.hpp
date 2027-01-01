#pragma once
#include <Arduino.h>

#define FW "v6.0"                    // Firmware version

#define SEPARATOR "**********************************************************************"
#define UNDEFINED_FLOAT  -40400.0

#define UNDEFINED            0
#define COMFORTABLE          1
#define HOT                  2
#define COLD                 3
#define HUMID                4
#define DRY                  5
#define HOT_HUMID            6
#define HOT_DRY              7
#define COLD_HUMID           8
#define COLD_DRY             9
#define TEMP_UNDEFINED      -1
#define TEMP_COMFORTABLE     0
#define TEMP_TOO_HOT         1
#define TEMP_TOO_COLD        2
#define HUM_UNDEFINED       -1
#define HUM_COMFORTABLE      0
#define HUM_TOO_HUMID        1
#define HUM_TOO_DRY          2

#define OPENWEATHERMAP       0
#define WEATHERBIT           1
#define OPEN_METEO           2
#define GISMETEO             3
#define DAYS                 3

#define NETWORKS             3
#define PROVIDERS            2
#define THNG_FIELDS          8
#define NAROD_FIELDS         12

#define SSID_COUNT           30
#define SSID_LEN             33
#define IP_LEN               16
#define MAC_LEN              18
#define W_NAME_LEN           32
#define HOURLY_COUNT         40

#define HOUR                  0
#define MINUTE                1

#define MMHG                  0
#define HPA                   1

extern uint8_t dummy;

// Division of time into hours and minutes
inline unsigned int getTime(bool level, const char* time) {
    if(!time || time[2] != ':') return 0;
    unsigned int hour = (time[0] - '0') * 10 + (time[1] - '0');
    unsigned int minute = (time[3] - '0') * 10 + (time[4] - '0');
    if(hour > 23) hour = 0;
    if(minute > 59) minute = 0;

    return level ? minute : hour;
}