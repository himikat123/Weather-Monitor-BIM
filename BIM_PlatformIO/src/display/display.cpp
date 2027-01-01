#include <Arduino.h>
#include <LittleFS.h>
#include <TimeLib.h>
#include <TJpg_Decoder.h>

#include "./display.hpp"
#include "../pinout.hpp"

Display* Display::_instance = nullptr;

bool Display::_tftOutput(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
    if(_instance == nullptr || y >= _instance->tft.height()) return 0;
    _instance->tft.pushImage(x, y, w, h, bitmap);
    return 1;
}

/**
 * Display and fonts initialisation
 */
void Display::init(void) {
    _instance = this;

    const char* fonts[4] = { FONT_14_FILE, FONT_18_FILE, FONT_21_FILE, FONT_29_FILE };
    for(uint8_t i = 0; i < 4; i++) {
        char path[32];
        snprintf(path, sizeof(path), "%s.vlw", fonts[i]);
        if(!LittleFS.exists(path)) {
            Serial.printf("Font %s missing in LittleFS, did you upload it?\n", path);
            while(1) yield();
        }
    }
  
    tft.begin();
    tft.setRotation(3);

    tft.setSwapBytes(true);
    TJpgDec.setJpgScale(1);
    TJpgDec.setCallback(_tftOutput);

    pinMode(TFT_BACKLIGHT, OUTPUT);
    tft.fillScreen(0);
    brightness(128);
    _showLogo();
    tft.fillScreen(0);
    _drawSkeleton();
}

/**
 * Display refresh
 */
void Display::refresh() {
    unsigned int bright = _getBrightness();
    if(_brightReduc) bright = (unsigned int)round(bright / 2);
    if(bright < 1) bright = 1;
    if(_prevBright != bright) {
        unsigned int br = (bright > 100) ? 100 : bright;
        float r = 100.0f * log10(2.0f) / log10(255.0f);
        brightness(br == 0 ? 0 : round(pow(2.0f, (br / r))));
        _prevBright = bright;
    }

    _showTime();
    _showWeekday();
    _showVoltageOrPercentage();
    _showBatteryLevel();
    _showAntenna();
    _showComfort();
    _showTemperatureInside();
    _showHumidityInside();
    _showWeatherIcon();
    _showDescription();
    _showTemperatureOutside();
    _showHumidityOutside();
    _showPressure();
    _showWindSpeed();
    _showWindDirection();
    _showIPaddress();
    _showWeekdays();
    _showForecastTemps();
    _showForecastIcons();
    _showForecastWinds();

    _forced = false;
}

/**
 * Change backlight brightness
 */
void Display::brightness(unsigned int bright) {
    if(bright < 1024) analogWrite(TFT_BACKLIGHT, bright);
}

void Display::setNetworkState(bool isApMode, int rssi) {
    _isApMode = isApMode;
    _rssi = rssi;
}

void Display::setBrightReduc() {
    _brightReduc = true;
}

void Display::sleep() {
    analogWrite(TFT_BACKLIGHT, 0);
    tft.writecommand(0x10);
    delay(5);
}