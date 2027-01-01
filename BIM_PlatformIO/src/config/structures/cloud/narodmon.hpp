#pragma once
#include <Arduino.h>
#include "../../../globals.hpp"

class Config;

struct NarodmonSendStruct {
    private:
        unsigned int _period = 0; // Period for data sending (minutes) 0...999
        unsigned int _sensors[NAROD_FIELDS] = { 0 }; // Data sources to send
        unsigned int _types[NAROD_FIELDS] = { 0 }; // Wired sensor data types to send
        char _lon[11] = ""; // Longitude for Narodmon
        char _lat[11] = ""; // Latitude for Narodmon
        char _name[17] = "BIM"; // Sensor name
        char _metrics[NAROD_FIELDS][17] { 0 }; // Sensor metrics to send to Narodmon fields
        friend class Config;

    public:
        const unsigned int period() const { return (_period > 999) ? 5 : _period; }
        const unsigned int sensors(unsigned int num) const { return (num >= NAROD_FIELDS) ? 0 : _sensors[num]; }
        const unsigned int types(unsigned int num) const { return (num >= NAROD_FIELDS) ? 0 : _types[num]; }
        const char* lon() const { return _lon; }
        const char* lat() const { return _lat; }
        const char* name() const { return _name; }
        const char* metrics(unsigned int num) const { return (num >= NAROD_FIELDS) ? (char*) "" : _metrics[num]; }
};