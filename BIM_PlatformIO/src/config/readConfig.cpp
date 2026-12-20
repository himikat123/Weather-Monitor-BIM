#include <Arduino.h>
#include <ArduinoJson.h> // v7.0.3 https://arduinojson.org/?utm_source=meta&utm_medium=library.properties

#include "./config.hpp"

void Config::readConfig(void) {
    /* Read config file */
    Serial.println(SEPARATOR);
    Serial.print("Read config file... ");
    File file = LittleFS.open("/config.json", "r");
    if(file) {
        while(file.available()) {
            JsonDocument conf;

            DeserializationError error = deserializeJson(conf, file);
            if(!error) {
                //WiFi network
                for(unsigned int i=0; i<NETWORKS; i++) {
                    _copy(conf["network"]["ssid"][i], network._ssid[i]);
                    _copy(conf["network"]["pass"][i], network._pass[i]);
                }
                _copy(conf["network"]["type"], network._type);
                _copy(conf["network"]["ip"], network._ip);
                _copy(conf["network"]["mask"], network._mask);
                _copy(conf["network"]["gw"], network._gw);
                _copy(conf["network"]["dns1"], network._dns1);
                _copy(conf["network"]["dns2"], network._dns2);

                // Access point
                _copy(conf["accessPoint"]["ssid"], accessPoint._ssid);
                _copy(conf["accessPoint"]["pass"], accessPoint._pass);
                _copy(conf["accessPoint"]["chnl"], accessPoint._chnl);
                _copy(conf["accessPoint"]["ip"], accessPoint._ip);
                _copy(conf["accessPoint"]["mask"], accessPoint._mask);

                // Weather
                for(unsigned int i=0; i<PROVIDERS; i++) _copy(conf["weather"]["appid"][i], weather._appid[i]);
                _copy(conf["weather"]["city"], weather._city);
                _copy(conf["weather"]["cityid"], weather._cityid);
                _copy(conf["weather"]["lon"], weather._lon);
                _copy(conf["weather"]["lat"], weather._lat);
                _copy(conf["weather"]["provider"], weather._provider);
                _copy(conf["weather"]["citysearch"], weather._citysearch);
                _copy(conf["weather"]["corr"]["t"], weather._tempCorr);
                _copy(conf["weather"]["corr"]["h"], weather._humCorr);
                _copy(conf["weather"]["corr"]["p"], weather._presCorr);

                // Localization 
                _copy(conf["lang"], _lang);
                _copy(conf["units"]["pres"], _units_pres);

                // Clock
                _copy(conf["clock"]["format"], clock._format);
                _copy(conf["clock"]["ntp"], clock._ntp);
                _copy(conf["clock"]["utc"], clock._utc);
                _copy(conf["clock"]["dlst"], clock._dlst);
                _copy(conf["clock"]["ntp_period"], clock._ntpPeriod);

                // Display
                _copy(conf["display"]["dayTime"], display._dayTime);
                _copy(conf["display"]["nightTime"], display._nightTime);
                _copy(conf["display"]["brightMethod"], display.brightness._method);
                _copy(conf["display"]["brightness"]["day"], display.brightness._day);
                _copy(conf["display"]["brightness"]["night"], display.brightness._night);
                _copy(conf["display"]["lightSensor"], display.lightSensor._type);
                _copy(conf["display"]["lightSensor_sensitivity"], display.lightSensor._sensitivity);
                _copy(conf["display"]["source"]["tempOut"]["sens"], display.source.tempOut._sens);
                _copy(conf["display"]["source"]["tempOut"]["thing"], display.source.tempOut._thing);
                _copy(conf["display"]["source"]["humOut"]["sens"], display.source.humOut._sens);
                _copy(conf["display"]["source"]["humOut"]["thing"], display.source.humOut._thing);
                _copy(conf["display"]["source"]["presOut"]["sens"], display.source.presOut._sens);
                _copy(conf["display"]["source"]["presOut"]["thing"], display.source.presOut._thing);
                _copy(conf["display"]["source"]["tempIn"]["sens"], display.source.tempIn._sens);
                _copy(conf["display"]["source"]["tempIn"]["thing"], display.source.tempIn._thing);
                _copy(conf["display"]["source"]["humIn"]["sens"], display.source.humIn._sens);
                _copy(conf["display"]["source"]["humIn"]["thing"], display.source.humIn._thing);
                _copy(conf["display"]["source"]["volt"]["sens"], display.source.volt._sens);
                _copy(conf["display"]["source"]["volt"]["thing"], display.source.volt._thing);
                _copy(conf["display"]["source"]["volt"]["thingType"], display.source.volt._thingType);
                _copy(conf["display"]["source"]["bat"]["sens"], display.source.bat._sens);
                _copy(conf["display"]["source"]["bat"]["thing"], display.source.bat._thing);
                _copy(conf["display"]["source"]["descr"], display.source._descr);

                // Sensors
                _copy(conf["sensors"]["bme280"]["t"], sensors.bme280._tempCorr);
                _copy(conf["sensors"]["bme280"]["h"], sensors.bme280._humCorr);
                _copy(conf["sensors"]["bme280"]["p"], sensors.bme280._presCorr);
                _copy(conf["sensors"]["bmp180"]["t"], sensors.bmp180._tempCorr);
                _copy(conf["sensors"]["bmp180"]["p"], sensors.bmp180._presCorr);
                _copy(conf["sensors"]["sht21"]["t"], sensors.sht21._tempCorr);
                _copy(conf["sensors"]["sht21"]["h"], sensors.sht21._humCorr);
                _copy(conf["sensors"]["dht22"]["t"], sensors.dht22._tempCorr);
                _copy(conf["sensors"]["dht22"]["h"], sensors.dht22._humCorr);
                _copy(conf["sensors"]["ds18b20"]["t"], sensors.ds18b20._tempCorr);
                _copy(conf["sensors"]["esp32"]["t"], sensors.esp32._tempCorr);
                _copy(conf["sensors"]["max44009"]["l"], sensors.max44009._lightCorr);
                _copy(conf["sensors"]["bh1750"]["l"], sensors.bh1750._lightCorr);
                _copy(conf["sensors"]["analog"]["v"], sensors.analog._voltageCorr);

                // Thingspeak send
                _copy(conf["thingspeakSend"]["period"], cloud.thingspeakSend._period);
                _copy(conf["thingspeakSend"]["channelID"], cloud.thingspeakSend._channelID);
                _copy(conf["thingspeakSend"]["wrkey"], cloud.thingspeakSend._wrkey);
                _copy(conf["thingspeakSend"]["rdkey"], cloud.thingspeakSend._rdkey);
                for(unsigned int i=0; i<THNG_FIELDS; i++) {
                    _copy(conf["thingspeakSend"]["fields"][i], cloud.thingspeakSend._fields[i]);
                    _copy(conf["thingspeakSend"]["types"][i], cloud.thingspeakSend._types[i]);
                }

                // Thingspeak receive
                _copy(conf["thingspeakReceive"]["period"], cloud.thingspeakReceive._period);
                _copy(conf["thingspeakReceive"]["channelID"], cloud.thingspeakReceive._channelID);
                _copy(conf["thingspeakReceive"]["rdkey"], cloud.thingspeakReceive._rdkey);
                _copy(conf["thingspeakReceive"]["expire"], cloud.thingspeakReceive._expire);

                // Narodmon send
                _copy(conf["narodmonSend"]["period"], cloud.narodmonSend._period);
                _copy(conf["narodmonSend"]["lon"], cloud.narodmonSend._lon);
                _copy(conf["narodmonSend"]["lat"], cloud.narodmonSend._lat);
                _copy(conf["narodmonSend"]["name"], cloud.narodmonSend._name);
                for(unsigned int i=0; i<NAROD_FIELDS; i++) {
                    _copy(conf["narodmonSend"]["sensors"][i], cloud.narodmonSend._sensors[i]);
                    _copy(conf["narodmonSend"]["metrics"][i], cloud.narodmonSend._metrics[i]);
                    _copy(conf["narodmonSend"]["types"][i], cloud.narodmonSend._types[i]);
                }


                // Comfort
                _copy(conf["comfort"]["temp"]["source"], comfort.temp._source);
                _copy(conf["comfort"]["temp"]["thing"], comfort.temp._thing);
                _copy(conf["comfort"]["temp"]["min"], comfort.temp._min);
                _copy(conf["comfort"]["temp"]["max"], comfort.temp._max);
                _copy(conf["comfort"]["hum"]["source"], comfort.hum._source);
                _copy(conf["comfort"]["hum"]["thing"], comfort.hum._thing);
                _copy(conf["comfort"]["hum"]["min"], comfort.hum._min);
                _copy(conf["comfort"]["hum"]["max"], comfort.hum._max);

                // Account
                _copy(conf["account"]["name"], account._name);
                _copy(conf["account"]["required"], account._required);

                Serial.println("done");
            }
            else {
                Serial.println(" Configuration file corrupted");
                break;
            }
        }
    }
    else Serial.println(" No configuration file found");

    /* Read user file */
    Serial.print("Read user file... ");
    File uFile = LittleFS.open("/user.us", "r");
    if(uFile) {
        while(uFile.available()) {
            String json = uFile.readString();
            JsonDocument conf;
            DeserializationError error = deserializeJson(conf, json);
            if(!error) {
                _copy(conf["pass"], account._pass);
                Serial.println("done");
            }
            else {
                Serial.println(" User file corrupted");
                break;
            }
        }
    }
    else Serial.println(" No user file found");
}