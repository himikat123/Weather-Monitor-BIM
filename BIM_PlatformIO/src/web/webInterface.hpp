#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include "FS.h"
#include <LittleFS.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266mDNS.h>
#include <ESP8266SSDP.h>

#include "./websocket.hpp"

class WebInterface {
    public:
        WebInterface();

        void init();
        void loop();
        bool hasClient() { return _websocket.hasClient(); }

    private:
        WiFiClient client;
        ESP8266WebServer _server;
        WebSocket _websocket;
        File fsUploadFile;

        unsigned long _ws_update = 0;
        String _web_filelist = "";
        size_t _fsUsed = 0;
        size_t _fsTotal = 0;
        size_t content_len = 0;

        template<typename T>
        void updateIfNeeded(T& sensor, JsonObject& root) {
            if(sensor.updated) {
                sensor.toJson(root);
                sensor.updated = false;
            }
        }

        void _wsData();
        void _fsInfoUpdate();
        void _appendToFsList(const char* text);
        void _listAllFilesInDir(const char* dirname);
        String _webTimeString(unsigned int tm);
        String _webGetContentType(String filename);
        bool _webFileRead(String path);
        bool _webGetFile(String uri);
        void _webSens();
        bool _webIsLogged(bool answer);
        void _webLogin();
        void _webSave();
        void _webRestart();
        void _webNetlist();
        void _webChangeLang();
        void _webBright();
        void _webSensitivity();
        void _webSyncClock();
        void _webSyncdialog();
        void _webChangePass();
        void _webDefault();
        void _webDebugWeather();
        void _webFileUpload();
        void _webFileDelete();
        void _webFileRename();
};