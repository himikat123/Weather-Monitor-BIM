#include <Arduino.h>
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI

#include "./display.hpp"

/**
 * Draw the skeleton of the display, including frames and icons
 */
void Display::_drawSkeleton() {
    tft.drawFastHLine(0, 80, 319, FRAME_COLOR);
    tft.drawFastVLine(143, 2, 75, FRAME_COLOR);
    tft.drawSmoothRoundRect(0, 165, 10, 10, 106, 74, FRAME_COLOR, BG_COLOR);
    tft.drawSmoothRoundRect(106, 165, 10, 10, 106, 74, FRAME_COLOR, BG_COLOR);
    tft.drawSmoothRoundRect(212, 165, 10, 10, 107, 74, FRAME_COLOR, BG_COLOR);
    _showImg(145, 48, "/img/symb/home.jpg");
    _showImg(243, 48, "/img/symb/hum.jpg");
    _showImg(62, 104, "/img/symb/temp+.jpg");
    _showImg(143, 109, "/img/symb/hum.jpg");
    _showImg(222, 109, "/img/symb/pres.jpg");
    _showImg(61, 146, "/img/symb/wind.jpg");
}