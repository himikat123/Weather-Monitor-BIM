#include <Arduino.h>
#include <ESP8266HTTPClient.h>
#include <TimeLib.h>

#include "./weather.hpp"
#include "../config/config.hpp"
#include "../state/state.hpp"
#include "../globals.hpp"

void Weather::_updateOpenWeatherDaily(void) {
    String appid = String(config.weather.appid(OPENWEATHERMAP));
    if(appid == "") {
        Serial.println("OpenWeatherMap: No APPID");
        return;
    }

    Serial.println(SEPARATOR);
    Serial.println("OpenWeatherMap: daily forecast update... ");

    String url;
    url.reserve(220);
    url = "http://api.openweathermap.org/data/2.5/forecast?appid=" + appid;
    if(config.weather.citysearch() == 0) url += "&q=" + String(config.weather.city());
    else if(config.weather.citysearch() == 1) url += "&id=" + String(config.weather.cityid());
    else if(config.weather.citysearch() == 2) url += "&lat=" + String(config.weather.lat()) + "&lon=" + String(config.weather.lon());
    url += "&units=metric&cnt=24";

    if(state.debugWether) Serial.println(url);

    WiFiClient dailyClient;
    HTTPClient clientDaily;
    clientDaily.setTimeout(8000);

    if(clientDaily.begin(dailyClient, url)) {
        clientDaily.addHeader("Connection", "close");
        int httpCode = clientDaily.GET();

        if(httpCode == HTTP_CODE_OK) {
            JsonDocument filter;
            filter["city"]["timezone"] = true;
            filter["list"][0]["dt"] = true;
            filter["list"][0]["main"]["temp_min"] = true;
            filter["list"][0]["main"]["temp_max"] = true;
            filter["list"][0]["wind"]["speed"] = true;
            filter["list"][0]["weather"][0]["icon"] = true;

            JsonDocument forecast;
            DeserializationError error = deserializeJson(forecast, clientDaily.getStream(), DeserializationOption::Filter(filter));
            if(error) {
                Serial.println("OpenWeatherMap: daily forecast deserialization error");
                clientDaily.end();
                dailyClient.stop();
                return;
            }

            for(unsigned int k=0; k<DAYS; k++) {
                state.weather.daily.tMax[k] = (k == 0) ? state.weather.temp : -40400.0f;
                state.weather.daily.tMin[k] = (k == 0) ? state.weather.temp : 40400.0f;
                state.weather.daily.wind[k] = (k == 0) ? state.weather.wind.speed : -1.0f;
                state.weather.daily.icon[k] = (k == 0) ? state.weather.icon : 0;
            }

            long tzOffset = forecast["city"]["timezone"] | (config.clock.utc() * 3600L);
            unsigned int targetWd[3];
            targetWd[0] = weekday(now());
            targetWd[1] = (targetWd[0] % 7) + 1;
            targetWd[2] = (targetWd[1] % 7) + 1;

            JsonArray list = forecast["list"];
            for(JsonObject item : list) {
                time_t dt = (item["dt"] | 0L) + tzOffset;
                unsigned int itemWd = weekday(dt);

                for(unsigned int k=0; k<DAYS; k++) {
                    if(itemWd == targetWd[k]) {
                        float tMax = item["main"]["temp_max"] | -40400.0f;
                        float tMin = item["main"]["temp_min"] | -40400.0f;
                        float wind = item["wind"]["speed"] | -1.0f;
                        unsigned int icon = atoi(item["weather"][0]["icon"] | "0");

                        if(tMax > -100.0f && state.weather.daily.tMax[k] < tMax) state.weather.daily.tMax[k] = tMax;
                        if(tMin < 100.0f && state.weather.daily.tMin[k] > tMin) state.weather.daily.tMin[k] = tMin;
                        if(state.weather.daily.wind[k] < wind) state.weather.daily.wind[k] = wind;
                        if(state.weather.daily.icon[k] < icon) state.weather.daily.icon[k] = icon;
                        break;
                    }
                }
            }

            state.weather.daily.time = now();
            Serial.print("OpenWeatherMap: daily forecast updated successfully at: ");
            Serial.printf("%02d:%02d:%02d\r\n", hour(), minute(), second());
        }
        else Serial.printf("OpenWeatherMap: daily forecast update error, code: %d\r\n", httpCode);
        
        clientDaily.end();
        dailyClient.stop();
    }
}