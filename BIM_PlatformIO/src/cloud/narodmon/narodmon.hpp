#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>

#include "../../agregateData/sendData/agregateSendData.hpp"

class Narodmon {
    public: 
        void send();
    
    private:
        AgregateSendData agregateSendData;
        WiFiClient client;
        String _fieldsPrepare(unsigned int fieldNum, const char* metrics, const String& mac);
};