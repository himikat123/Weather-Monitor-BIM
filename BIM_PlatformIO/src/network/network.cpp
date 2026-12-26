#include <Arduino.h>
#include <ESP8266WiFi.h>

#include "./network.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"

/**
 * Checking for internet access
 */
bool Network::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

/**
 * Connect to WiFi network
 */
void Network::connect() {
    Serial.println(SEPARATOR);
    Serial.println("Connecting to WiFi...");
    Serial.println("Known networks:");

    bool anySSID = false;
    for(unsigned int i=0; i<NETWORKS; i++) {
        if(config.network.ssid(i)[0] != '\0') {
            Serial.printf("\tNet %d: %s\r\n", i, config.network.ssid(i));
            anySSID = true;
        }
    }

    if(anySSID) {
        WiFi.persistent(false);
        WiFi.setSleepMode(WIFI_NONE_SLEEP);
        if(!state.apMode) {
            WiFi.mode(WIFI_STA);
            WiFi.disconnect();
        }

        if(WiFi.status() != WL_CONNECTED) {
            int numberOfNetworks = WiFi.scanNetworks();
            int knownNetwork = -1;
            for(int i=0; i<numberOfNetworks; i++) {
                for(int k=0; k<NETWORKS; k++) {
                    if(WiFi.SSID(i) == config.network.ssid(k)) {
                        knownNetwork = k;
                        break;
                    }
                }
                if(knownNetwork >= 0) break;
            }
            WiFi.scanDelete();

            if(knownNetwork >= 0) {
                Serial.print("Connecting to "); Serial.println(config.network.ssid(knownNetwork));
                _connecting(knownNetwork);
            } 
            else {
                Serial.println("No known networks found, trying network 1 (hidden)");
                _connecting(0); 
            }
        }
    } 
    else {
        Serial.println("No WiFi networks configured");
        runAccessPoint();
    }
}

void Network::_connecting(uint8_t num) {
    if(config.network.type()) {
        Serial.println("Configure static IP address");
        IPAddress ip, subnet, gateway, dns1, dns2;
        if(
            ip.fromString(config.network.ip()) && 
            gateway.fromString(config.network.gw()) && 
            subnet.fromString(config.network.mask()) &&
            dns1.fromString(config.network.dns1()) && 
            dns2.fromString(config.network.dns2())
        ) {
            WiFi.config(ip, gateway, subnet, dns1, dns2);
        } 
        else {
            Serial.println("Error, switching back to dynamic IP");
            WiFi.config(0U, 0U, 0U);
        }
    } 
    else WiFi.config(0U, 0U, 0U);

    WiFi.hostname("BIM");
    WiFi.begin(config.network.ssid(num), config.network.pass(num));

    unsigned int attempts = 0;
    while(WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        if(++attempts > 30) break;
    }

    if(WiFi.status() == WL_CONNECTED) {
        Serial.println(" connected");
        Serial.print("IP address: "); Serial.println(WiFi.localIP().toString());
        WiFi.setAutoReconnect(true);
    } 
    else Serial.println(" failed");
}

/**
 * Start Access point
 */
void Network::runAccessPoint() {
    if(!state.apMode) {
        state.apMode = true;
        Serial.println();
        Serial.println(SEPARATOR);
        Serial.println("Start Access Point mode");
        Serial.print("Network: "); Serial.println(config.accessPoint.ssid());
        Serial.print("Password: "); Serial.println(config.accessPoint.pass());
        Serial.print("IP address: "); Serial.println(config.accessPoint.ip());

        WiFi.persistent(false);
        WiFi.setSleepMode(WIFI_NONE_SLEEP);
        WiFi.setAutoReconnect(false);

        WiFi.mode(WIFI_AP_STA);

        IPAddress apIp, apMask;
        if(apIp.fromString(config.accessPoint.ip()) && apMask.fromString(config.accessPoint.mask())) {
            WiFi.softAPConfig(apIp, apIp, apMask);
        }
        WiFi.softAP(config.accessPoint.ssid(), config.accessPoint.pass(), config.accessPoint.chnl());

        Serial.println(SEPARATOR);
        Serial.println();
    }
}

/**
 * Scan available networks
 */
void Network::startAsyncScan() {
    if(WiFi.scanComplete() != WIFI_SCAN_RUNNING) {
        WiFi.scanNetworks(true);
    }
}

void Network::checkAsyncScan() {
    int n = WiFi.scanComplete();
    if(n >= 0) {
        state.network.nets = (n > SSID_COUNT) ? SSID_COUNT : n;
        for(unsigned int i=0; i<state.network.nets; i++) {
            WiFi.SSID(i).toCharArray(state.network.ssids[i], sizeof(state.network.ssids[i]));
            state.network.rssis[i] = abs(WiFi.RSSI(i));
        }
        WiFi.scanDelete();
    }
}

void Network::requestScan() {
    _scanRequested = true;
}

void Network::handleScan() {
    if(_scanRequested) {
        _scanRequested = false;
        startAsyncScan();
    }
    checkAsyncScan();
}