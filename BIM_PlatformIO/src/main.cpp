/**
 *  Weather Monitor BIM v6.0
 *  https://github.com/himikat123/Weather-Monitor-BIM
 *
 *  © himikat123@gmail.com, Nürnberg, Deutschland, 2016-2027
 *
 */

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "FS.h"
#include <LittleFS.h>

#include "./globals.hpp"
#include "./pinout.hpp"
#include "./config/config.hpp"
#include "./state/state.hpp"
#include "./sensors/sensors.hpp"
#include "./network/network.hpp"
#include "./timeNTP/timeNTP.hpp"
#include "./weather/weather.hpp"
#include "./comfort/comfort.hpp"
#include "./cloud/thingspeak/thingspeak.hpp"
#include "./cloud/narodmon/narodmon.hpp"
#include "./display/display.hpp"
#include "./web/webInterface.hpp"

WebInterface webInterface;
TimeNTP timeNTP;
Comfort comfort;
Narodmon narodmon;
Display display;

unsigned long prevSensorsRead   = 0;
unsigned long prevDisplayUpdate = 0;
unsigned long prevNtpSync       = 0;
unsigned long prevWeatherUpdate = 0;
unsigned long prevThingSend     = 0;
unsigned long prevThingReceive  = 0;
unsigned long prevNarodmonSend  = 0;
unsigned long prevWiFiCheck     = 0;
unsigned long btnPressTime      = 0;
unsigned long sleepStartMs      = 0;

/**
 * Handle Settings button
 */
void handleSettingsButton() {
    if(digitalRead(SETTINGS_BUTTON_PIN) == LOW) {
        if(btnPressTime == 0) btnPressTime = millis();
        else if(millis() - btnPressTime > 3000 && !state.apMode) {
            network.runAccessPoint();
            display.setNetworkState(true, 0);
        }
    } 
    else btnPressTime = 0;
}

void setup() {
    Serial.begin(74880);
    Serial.println();
    Serial.println(SEPARATOR);
    Serial.printf("*    Weather Monitor BIM %s    © himikat123@gmail.com   2016-2027  *\r\n", FW);
    Serial.println(SEPARATOR);

    pinMode(SETTINGS_BUTTON_PIN, INPUT_PULLUP);

    if(!LittleFS.begin()) {
        Serial.println("LittleFS mount failed!");
        while(1) yield();
    }

    config.readConfig();
    state.filesystem.fsInfoUpdate = true;

    sensors.init();
    sensors.readTHP();
    sensors.readL();
    comfort.calculate();

    display.init();
    display.refresh();

    network.connect();
    state.net_connected = network.isConnected();
    display.setNetworkState(state.apMode, state.net_connected ? WiFi.RSSI() : 0);
    display.refresh();

    webInterface.init();

    if(state.net_connected) {
        timeNTP.syncNTP();
        prevNtpSync = millis();

        weather.update();
        prevWeatherUpdate = millis();

        comfort.calculate();
        display.refresh();
    }
}

void loop() {
    unsigned long nowMs = millis();

    webInterface.loop();
    network.handleScan();
    display.clockPoints();
    handleSettingsButton();

    // Check Wi-Fi state every 10 seconds
    if(nowMs - prevWiFiCheck >= 10000UL) {
        prevWiFiCheck = nowMs;
        bool connected = network.isConnected();
        if(state.net_connected != connected) {
            state.net_connected = connected;
            state.network.updated = true;
        }
        if(connected) {
            WiFi.SSID().toCharArray(state.network.ssid, sizeof(state.network.ssid));
            state.network.ch  = WiFi.channel();
            state.network.sig = WiFi.RSSI();
            WiFi.macAddress().toCharArray(state.network.mac, sizeof(state.network.mac));
            WiFi.localIP().toString().toCharArray(state.network.ip, sizeof(state.network.ip));
            WiFi.subnetMask().toString().toCharArray(state.network.mask, sizeof(state.network.mask));
            WiFi.gatewayIP().toString().toCharArray(state.network.gw, sizeof(state.network.gw));
            WiFi.dnsIP(0).toString().toCharArray(state.network.dns1, sizeof(state.network.dns1));
            WiFi.dnsIP(1).toString().toCharArray(state.network.dns2, sizeof(state.network.dns2));
        }
        display.setNetworkState(state.apMode, connected ? WiFi.RSSI() : 0);
    }

    // Read wired sensors every 5 seconds
    if(nowMs - prevSensorsRead >= 5000UL) {
        prevSensorsRead = nowMs;
        sensors.readTHP();
        sensors.readL();
        comfort.calculate();
    }

    // Check for sleep mode
    unsigned long sleepTimeoutMs = (unsigned long)config.sleep() * 60000UL;
    if(sleepTimeoutMs > 0) {
        if(webInterface.hasClient()) sleepStartMs = nowMs;
        unsigned long elapsedSleepMs = nowMs - sleepStartMs;
        if(elapsedSleepMs >= sleepTimeoutMs) {
            Serial.println("Going to deep sleep...");
            sensors.sleep();
            display.sleep();
            WiFi.disconnect(true);
            WiFi.mode(WIFI_OFF);
            delay(50);
            ESP.deepSleep(0);
        }
        else if(sleepTimeoutMs > 5000UL && elapsedSleepMs >= (sleepTimeoutMs - 5000UL)) {
            display.setBrightReduc();
        }
    }

    // Display update every 100 milliseconds
    if(nowMs - prevDisplayUpdate >= 100UL) {
        prevDisplayUpdate = nowMs;
        display.refresh();
    }

    // Cloud routines
    if(state.net_connected) {
        // Sync NTP
        unsigned long ntpPeriodMs = (unsigned long)config.clock.ntpPeriod() * 60000UL;
        if(!state.clockSynchronized || (prevNtpSync == 0) || (ntpPeriodMs > 0 && nowMs - prevNtpSync >= ntpPeriodMs)) {
            prevNtpSync = nowMs;
            timeNTP.syncNTP();
        }

        // Weather update (every 30 minutes)
        if((prevWeatherUpdate == 0) || (nowMs - prevWeatherUpdate >= 1800000UL)) {
            prevWeatherUpdate = nowMs;
            weather.update();
            comfort.calculate();
        }

        // Receive data from ThingSpeak
        unsigned long thingRxMs = (unsigned long)config.cloud.thingspeakReceive.period() * 60000UL;
        if((prevThingReceive == 0) || (thingRxMs > 0 && nowMs - prevThingReceive >= thingRxMs)) {
            prevThingReceive = nowMs;
            thingspeak.receive();
            comfort.calculate();
        }

        // Send data to ThingSpeak
        unsigned long thingTxMs = (unsigned long)config.cloud.thingspeakSend.period() * 60000UL;
        if((prevThingSend == 0) || (thingTxMs > 0 && nowMs - prevThingSend >= thingTxMs)) {
            prevThingSend = nowMs;
            thingspeak.send();
        }

        // Send data to Narodmon
        unsigned long narodMs = (unsigned long)config.cloud.narodmonSend.period() * 60000UL;
        if((prevNarodmonSend == 0) || (narodMs > 0 && nowMs - prevNarodmonSend >= narodMs)) {
            prevNarodmonSend = nowMs;
            narodmon.send();
        }
    }
}