#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <TimeLib.h>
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

// Таймеры неблокирующих задач
unsigned long prevSensorsRead   = 0;
unsigned long prevDisplayUpdate = 0;
unsigned long prevNtpSync       = 0;
unsigned long prevWeatherUpdate = 0;
unsigned long prevThingSend     = 0;
unsigned long prevThingReceive  = 0;
unsigned long prevNarodmonSend  = 0;
unsigned long prevWiFiCheck     = 0;
unsigned long btnPressTime      = 0;

/**
 * Расчёт текущей яркости подсветки дисплея (0..100%)
 */
unsigned int getBrightness() {
    uint8_t method = config.display.brightness.method();

    // 3 - Постоянная яркость (берём дневную)
    if(method == 3) {
        return config.display.brightness.day();
    }

    // 2 - По расписанию (день / ночь)
    if(method == 2) {
        int nowMin   = hour() * 60 + minute();
        int dayMin   = config.display.dayTime(0) * 60 + config.display.dayTime(1);
        int nightMin = config.display.nightTime(0) * 60 + config.display.nightTime(1);

        bool isDayTime = (dayMin < nightMin)
            ? (nowMin >= dayMin && nowMin < nightMin)
            : (nowMin >= dayMin || nowMin < nightMin);

        return isDayTime ? config.display.brightness.day() : config.display.brightness.night();
    }

    // 0 или 1 - По датчику освещённости (0 = Аналоговый вход, 1 = MAX44009, 2 = BH1750)
    float lux = -1.0f;
    uint8_t sensType = config.display.lightSensor.type();
    if(sensType == 0) lux = sensors.get_analog_voltage() * 100.0f;
    else if(sensType == 1) lux = sensors.get_max44009_light();
    else if(sensType == 2) lux = sensors.get_bh1750_light();

    if(lux >= 0.0f) {
        float sens = config.display.lightSensor.sensitivity() / 50.0f;
        int br = (int)round(lux * sens);
        if(br < 1) br = 1;
        if(br > 100) br = 100;
        return br;
    }

    return config.display.brightness.day();
}

/**
 * Проверка удержания кнопки настроек (перевод в режим Точки Доступа)
 */
void handleSettingsButton() {
    if(digitalRead(SETTINGS_BUTTON_PIN) == LOW) {
        if(btnPressTime == 0) btnPressTime = millis();
        else if(millis() - btnPressTime > 3000 && !state.apMode) {
            network.runAccessPoint();
            display.setNetworkState(true, 0);
        }
    } else {
        btnPressTime = 0;
    }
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
    display.refresh(getBrightness());

    network.connect();
    state.net_connected = network.isConnected();
    display.setNetworkState(state.apMode, state.net_connected ? WiFi.RSSI() : 0);
    display.refresh(getBrightness());

    webInterface.init();

    // Первичная синхронизация при наличии интернета
    if(state.net_connected) {
        timeNTP.syncNTP();
        prevNtpSync = millis();

        weather.update();
        prevWeatherUpdate = millis();

        if(config.cloud.thingspeakReceive.period() > 0) {
            thingspeak.receive();
            prevThingReceive = millis();
        }

        comfort.calculate();
        display.refresh(getBrightness());
    }
}

void loop() {
    unsigned long nowMs = millis();

    // 1. Непрерывные задачи: веб-сервер, WebSockets, mDNS, сканирование Wi-Fi и мигающие точки часов
    webInterface.loop();
    network.handleScan();
    display.clockPoints();
    handleSettingsButton();

    // 2. Проверка статуса Wi-Fi каждые 10 секунд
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

    // 3. Опрос проводных датчиков каждые 5 секунд
    if(nowMs - prevSensorsRead >= 5000UL) {
        prevSensorsRead = nowMs;
        sensors.readTHP();
        sensors.readL();
        comfort.calculate();
    }

    // 4. Обновление экрана каждую 1 секунду (перерисуются только изменившиеся элементы)
    if(nowMs - prevDisplayUpdate >= 1000UL) {
        prevDisplayUpdate = nowMs;
        display.refresh(getBrightness());
    }

    // 5. Сетевые задачи (NTP, Погода, ThingSpeak, Narodmon)
    if(state.net_connected) {
        // Синхронизация времени NTP
        unsigned long ntpPeriodMs = (unsigned long)config.clock.ntpPeriod() * 60000UL;
        if(!state.clockSynchronized || (ntpPeriodMs > 0 && nowMs - prevNtpSync >= ntpPeriodMs)) {
            prevNtpSync = nowMs;
            timeNTP.syncNTP();
        }

        // Обновление прогноза погоды (раз в 20 минут)
        if(nowMs - prevWeatherUpdate >= 1200000UL) {
            prevWeatherUpdate = nowMs;
            weather.update();
            comfort.calculate();
        }

        // Приём данных из ThingSpeak
        unsigned long thingRxMs = (unsigned long)config.cloud.thingspeakReceive.period() * 60000UL;
        if(thingRxMs > 0 && nowMs - prevThingReceive >= thingRxMs) {
            prevThingReceive = nowMs;
            thingspeak.receive();
            comfort.calculate();
        }

        // Отправка данных в ThingSpeak
        unsigned long thingTxMs = (unsigned long)config.cloud.thingspeakSend.period() * 60000UL;
        if(thingTxMs > 0 && nowMs - prevThingSend >= thingTxMs) {
            prevThingSend = nowMs;
            thingspeak.send();
        }

        // Отправка данных на Narodmon.ru
        unsigned long narodMs = (unsigned long)config.cloud.narodmonSend.period() * 60000UL;
        if(narodMs > 0 && nowMs - prevNarodmonSend >= narodMs) {
            prevNarodmonSend = nowMs;
            narodmon.send();
        }
    }
}