#include <Arduino.h>

#include "./webInterface.hpp"
#include "../network/network.hpp"
#include "../sensors/sensors.hpp"
#include "../globals.hpp"

WebInterface::WebInterface() : 
    _server(80), 
    _websocket(88, 1) 
{ }

void WebInterface::init() {
    _server.on("/data.json",         HTTP_GET,  [this]() { _webSens(); });
    _server.on("/esp/login",         HTTP_POST, [this]() { _webLogin(); });
    _server.on("/esp/saveConfig",    HTTP_POST, [this]() { _webSave(); });
    _server.on("/esp/restart",       HTTP_GET,  [this]() { _webRestart(); });
    _server.on("/esp/netlist",       HTTP_GET,  [this]() { _webNetlist(); });
    _server.on("/esp/changelang",    HTTP_GET,  [this]() { _webChangeLang(); });
    _server.on("/esp/bright",        HTTP_GET,  [this]() { _webBright(); });
    _server.on("/esp/sensitivity",   HTTP_GET,  [this]() { _webSensitivity(); });
    _server.on("/esp/syncClock",     HTTP_GET,  [this]() { _webSyncClock(); });
    _server.on("/esp/syncdialog",    HTTP_GET,  [this]() { _webSyncdialog(); });
    _server.on("/esp/changePass",    HTTP_POST, [this]() { _webChangePass(); });
    _server.on("/esp/defaultConfig", HTTP_POST, [this]() { _webDefault(); });
    _server.on("/debug/weather",     HTTP_GET,  [this]() { _webDebugWeather(); });
    _server.on("/esp/delete",        HTTP_POST, [this]() { _webFileDelete(); });
    _server.on("/esp/rename",        HTTP_POST, [this]() { _webFileRename(); });
    _server.on("/esp/fileUpload",    HTTP_POST, [this]() { _server.send(200, "text/plain", ""); }, [this]() { _webFileUpload(); });
    _server.on("/description.xml",   HTTP_GET,  [this]() { SSDP.schema(_server.client()); });
    _server.onNotFound([this]() { if(!_webGetFile(_server.uri())) { _server.send(404, "text/plain", "FileNotFound"); }});

    MDNS.begin("bim");

    _server.begin();
    _websocket.begin();

    SSDP.setSchemaURL("description.xml");
    SSDP.setHTTPPort(80);
    SSDP.setName("Weather monitor BIM");
    SSDP.setSerialNumber(ESP.getChipId());
    SSDP.setURL("/");
    SSDP.setModelName("BIM");
    SSDP.setModelNumber(FW);
    SSDP.setModelURL("https://radiokot.ru/circuit/digital/home/245/");
    SSDP.setManufacturer("himikat123@gmail.com");
    SSDP.setManufacturerURL("https://github.com/himikat123/Weather-Monitor-BIM");
    SSDP.setDeviceType("rootdevice");
    SSDP.begin();

    MDNS.addService("http", "tcp", 80);
}

void WebInterface::loop() {
    static unsigned long lastFsUpdate = 0;

    _server.handleClient();
    _websocket.loop();
    MDNS.update();

    if(_websocket.hasClient()) {
        if(millis() - _ws_update >= 1000) {
            _ws_update = millis();
            _wsData();
        }
    }

    if(millis() - lastFsUpdate >= 5000) {
        lastFsUpdate = millis();
        _fsInfoUpdate();
    }
}