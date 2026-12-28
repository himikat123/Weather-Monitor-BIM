#include <Arduino.h>
#include <ESP8266WiFi.h>
#include "./narodmon.hpp"

#include "../../config/config.hpp"
#include "../../globals.hpp"
#include "../../agregateData/sendData/agregateSendData.hpp"

/**
 * Send data to narodmon
 */
void Narodmon::send() {
    Serial.println(SEPARATOR);
    Serial.println("Send data to narodmon.ru... ");
    if(config.cloud.narodmonSend.lat()[0] == '\0' || config.cloud.narodmonSend.lon()[0] == '\0') {
        Serial.println("No coordinates");
        return;
    }

    String mac = WiFi.macAddress();
    mac.replace(":", "");

    String buf;
    buf.reserve(512); 

    buf = "#BIM" + mac;
    buf += "#" + String(config.cloud.narodmonSend.name());
    buf += "#" + String(config.cloud.narodmonSend.lat());
    buf += "#" + String(config.cloud.narodmonSend.lon());
    
    for(unsigned int i=0; i<NAROD_FIELDS; i++) {
        buf += _fieldsPrepare(i, config.cloud.narodmonSend.metrics(i), mac); 
    }
    buf += "\n##\r\n";

    client.setTimeout(3000);
    
    if(!client.connect("narodmon.ru", 8283)) {
        Serial.println("failed");
        client.stop();
        return;
    }

    client.print(buf);

    unsigned long timeout = millis();
    while(client.available() == 0) {
        if(millis() - timeout > 2000) {
            Serial.println("Client Timeout!");
            client.stop();
            return;
        }
        delay(10);
    }

    while(client.available()) {
        String line = client.readStringUntil('\n');
        line.trim();
        if(line.length() > 0) {
            Serial.println("Successful. Server returned: " + line);
        }
    }
    
    client.stop();
}

/**
 * Prepare data for the desired field according to the settings
 * @param field number
 * @return a string with field name and data
 */
String Narodmon::_fieldsPrepare(unsigned int fieldNum, const char* metrics, const String& mac) {
    if(metrics == nullptr || metrics[0] == '\0') return "";

    float data = agregateSendData.sendingData(
        config.cloud.narodmonSend.sensors(fieldNum),
        config.cloud.narodmonSend.types(fieldNum)
    );

    if(data != -40400.0f) {
        String field = "\n#" + String(metrics) + "_" + mac + "#" + String(data);
        return field;
    }

    return "";
}