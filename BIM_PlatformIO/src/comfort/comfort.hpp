#pragma once

#include "../globals.hpp"
#include "../agregateData/comfortData/agregateComfortData.hpp"

class Comfort {
    public:
        void calculate();

    private:
        AgregateComfortData agregateComfortData;

        float _temp = UNDEFINED_FLOAT;
        float _hum = UNDEFINED_FLOAT;
        int _tempLevel = TEMP_COMFORTABLE;
        int _humLevel = HUM_COMFORTABLE;
        bool _heater = false;
        bool _cooler = false;
        bool _humidifier = false;
        bool _dehumidifier = false;
};