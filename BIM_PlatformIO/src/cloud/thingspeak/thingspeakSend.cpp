#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include "./thingspeak.hpp"

#include "../../config/config.hpp"

/**
 * Send data to thingspeak
 */
void Thingspeak::send() {
    Serial.println(SEPARATOR);
    Serial.println("Send data to thingspeak.com... ");
    if(config.cloud.thingspeakSend.wrkey()[0] == '\0') {
        Serial.println("No Write API Key");
        return;
    }

    String url;
    url.reserve(256);
    url = "http://api.thingspeak.com/update?api_key=" + String(config.cloud.thingspeakSend.wrkey());
    for(unsigned int i = 0; i < 8; i++) {
        url += _fieldPrepare(i);
    }

    WiFiClient wifiClient;
    HTTPClient client;
    client.setTimeout(4000);

    if(client.begin(wifiClient, url)) {
        int httpCode = client.GET();
        if(httpCode == HTTP_CODE_OK) Serial.println("successful");
        else Serial.printf("error, code: %d\r\n", httpCode);
        client.end();
    }
}