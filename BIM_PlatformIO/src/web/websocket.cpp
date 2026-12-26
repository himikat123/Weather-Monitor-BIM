#include <Arduino.h>
#include <WebSocketsServer.h>
#include "./websocket.hpp"

void WebSocket::_handleEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
    if(num >= 6) return;

    switch(type) {
        case WStype_DISCONNECTED:
            _active[num] = false;
            break;
        case WStype_CONNECTED:
            _active[num] = true;
            break;
        case WStype_TEXT:
            _lastReceived = String((char*)payload);
            _hasNewMessage = true;
            break;
        default:
            break;
    }
}

WebSocket::WebSocket(uint16_t port, uint8_t maxClients) {
    wsServer = new WebSocketsServer(port);
    _maxClients = (maxClients > 6) ? 6 : maxClients;
}

void WebSocket::begin() {
    wsServer->begin();
    wsServer->onEvent([this](uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
        this->_handleEvent(num, type, payload, length);
    });
}

void WebSocket::loop() {
    wsServer->loop();
}

void WebSocket::sendText(const String& msg) {
    for(uint8_t i=0; i<_maxClients; i++) {
        if(_active[i]) wsServer->sendTXT(i, msg.c_str(), msg.length());
    }
}

void WebSocket::sendJson(const String& json) {
    sendText(json);
}

bool WebSocket::hasClient() {
    for(uint8_t i=0; i<_maxClients; i++) {
        if(_active[i]) return true;
    }
    return false;
}

bool WebSocket::available() {
    return _hasNewMessage;
}

String WebSocket::read() {
    _hasNewMessage = false;
    return _lastReceived;
}