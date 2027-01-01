#include <Arduino.h>
#include <ArduinoJson.h> // v7.0.3 https://arduinojson.org/?utm_source=meta&utm_medium=library.properties
#include <TimeLib.h> // v1.6.1 https://playground.arduino.cc/Code/Time/
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

#include "./thingspeak.hpp"
#include "../../timeNTP/timeNTP.hpp"
#include "../../config/config.hpp"
#include "../../state/state.hpp"

/**
 * Receive data from thingspeak
 */
void Thingspeak::receive() {
    Serial.println(SEPARATOR);
    Serial.println("Receive data from thingspeak.com... ");

    if(config.cloud.thingspeakReceive.channelID()[0] == '\0' || 
       config.cloud.thingspeakReceive.rdkey()[0] == '\0') {
        Serial.println("No Channel ID or Read API Key");
        return;
    }

    String url;
    url.reserve(200);
    url = "http://api.thingspeak.com/channels/" + String(config.cloud.thingspeakReceive.channelID());
    url += "/feeds.json?api_key=" + String(config.cloud.thingspeakReceive.rdkey()) + "&results=1";
    WiFiClient wifiClient;
    HTTPClient client;
    client.setTimeout(4000);

    if(client.begin(wifiClient, url)) {
        client.useHTTP10(true);
        int httpCode = client.GET();
        if(httpCode == HTTP_CODE_OK) {
            JsonDocument root;
            DeserializationError error = deserializeJson(root, client.getStream());
            if(error) {
                Serial.println("Deserialization error");
                client.end();
                return;
            }

            JsonObject feed = root["feeds"][0];
            const char* thing_tm = feed["created_at"];

            for(uint8_t i=0; i<8; i++) {
                char key[8];
                snprintf(key, sizeof(key), "field%u", i + 1);
                if(feed[key].is<float>() || feed[key].is<int>()) state.thing.data[i] = feed[key].as<float>();
                else if(feed[key].is<const char*>()) {
                    const char* valStr = feed[key].as<const char*>();
                    state.thing.data[i] = (valStr && valStr[0] != '\0') ? atof(valStr) : -40400.0f;
                }
                else state.thing.data[i] = -40400.0f;
            }

            if(thing_tm != nullptr) {
                int yr = 0, mo = 0, dy = 0, hr = 0, mn = 0, sc = 0;
                if(sscanf(thing_tm, "%d-%d-%dT%d:%d:%d", &yr, &mo, &dy, &hr, &mn, &sc) == 6) {
                    TimeElements tmth;
                    tmth.Year   = yr - 1970;
                    tmth.Month  = mo;
                    tmth.Day    = dy;
                    tmth.Hour   = hr;
                    tmth.Minute = mn;
                    tmth.Second = sc;

                    state.thing.time = makeTime(tmth);
                    state.thing.time += config.clock.utc() * 3600;
                    state.thing.time += (config.clock.dlst() && timeNTP.isSummertime()) ? 3600 : 0;
                }
            }

            Serial.printf("successfully updated at %02d:%02d:%02d\r\n", hour(), minute(), second());
            state.thing.updated = true;
        } 
        else Serial.printf("error, code: %d\r\n", httpCode);
        client.end();
    }
}