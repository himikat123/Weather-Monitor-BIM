/**
 *  Weather Monitor BIM32 v6.0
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
#include "./sensors/sensors.hpp"
#include "./network/network.hpp"
#include "./web/webInterface.hpp"
//#include "./displays/ili9341/ili9341.hpp"

/**
 * Arduino setup
 */
void setup() {
    Serial.begin(74880);
    Serial.println("");
    Serial.println(SEPARATOR);
    Serial.println(SEPARATOR);
    Serial.printf("*    Weather Monitor BIM %s    © himikat123@gmail.com   2016-2027  *\r\n", FW);
    Serial.println(SEPARATOR);
    Serial.println();

    pinMode(SETTINGS_BUTTON_PIN, INPUT);

    if(!LittleFS.begin()) {
        Serial.println("Flash FS initialisation failed!");
        while(1) yield();
    }

    config.readConfig();

    // display.init();
    // display.refresh(get_brightness());
    // clockPoints.attach(0.5, clockPointsToggle);

    sensors.init();

    network.connect();

    //webInterface.init();
}

void loop() {

    //webInterface.loop();
}