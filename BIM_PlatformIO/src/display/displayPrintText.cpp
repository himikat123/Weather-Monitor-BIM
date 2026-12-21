#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"

void Display::_printText(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const String& text, uint8_t font, uint8_t align, uint16_t color) {
    tft.fillRect(x, y, width, height, BG_COLOR);

    if(_loadedFont != font) {
        if(_loadedFont != 0) tft.unloadFont();
        if(font == FONT_14) tft.loadFont(FONT_14_FILE, LittleFS);
        else if(font == FONT_18) tft.loadFont(FONT_18_FILE, LittleFS);
        else if(font == FONT_21) tft.loadFont(FONT_21_FILE, LittleFS);
        else if(font == FONT_29) tft.loadFont(FONT_29_FILE, LittleFS);
        _loadedFont = font;
    }

    tft.setTextColor(color, BG_COLOR);

    int w = tft.textWidth(text);
    if(align == CENTER) {
        if(w < width) x += (width - w) / 2;
    }
    else if(align == RIGHT) {
        if(w + 4 < width) x += width - w - 4;
    }

    tft.setCursor(x, y);
    tft.print(text);
    tft.unloadFont();
}