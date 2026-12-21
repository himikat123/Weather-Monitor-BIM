#include <Arduino.h>
#include <TJpg_Decoder.h> // v1.0.8 https://github.com/Bodmer/TJpg_Decoder

#include "./display.hpp"

/**
 * Show a JPG image
 * @param x - x coordinate of the upper left corner of the image
 * @param y - y coordinate of the upper left corner of the image
 * @param img - path in the file system to the image file
 */
void Display::_showImg(uint16_t x, uint16_t y, const char* img) {
    if(LittleFS.exists(img)) TJpgDec.drawFsJpg(x, y, img, LittleFS);
}