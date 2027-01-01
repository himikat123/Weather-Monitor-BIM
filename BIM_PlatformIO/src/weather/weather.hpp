#pragma once

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

class Weather {
    public:
        static Weather& getInstance() {
            static Weather instance;
            return instance;
        }

        Weather(const Weather&) = delete;
        void operator=(const Weather&) = delete;

        void update();
        float get_currentTemp();
        float get_currentHum();
        float get_currentPres();
        float get_currentWindSpeed();
        int get_currentWindDir();
        unsigned int get_currentIcon();
        bool get_isDay();
        String get_description();
        time_t get_currentUpdated();

        float get_dailyDayTemp(unsigned int num);
        float get_dailyNightTemp(unsigned int num);
        float get_dailyWindSpeed(unsigned int num);
        unsigned int get_dailyIcon(unsigned int num); 

    private:
        Weather() {}

        float _lon = 0.0;
        float _lat = 0.0;
        WiFiClient client; 
        unsigned int _convertIcon(int code);
        const char* _openMeteoCode2Description(uint8_t code);
        unsigned int _openMeteoIcon(int code);
        unsigned int _weatherbitIcon(int code);
        void _updateOpenWeatherDaily();
        void _updateWeatherbitDaily();
        void _updateOpenMeteoDaily();
        void _updateGismeteo();
        void _parseGismeteoStream(WiFiClient* stream);
        String _getXmlAttr(const String& block, const String& attrName);
        int _parseGismeteoWindDir(int id);
        int _convertGismeteoIcon(const String& gisIcon);
        int _getDescIdxFromIcon(int iconId);
};

inline Weather& weather = Weather::getInstance();