#pragma once
#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI
#include "../agregateData/lcdData/agregateLcdData.hpp"

class Display {
    static constexpr int LEFT = 0;
    static constexpr int CENTER = 1;
    static constexpr int RIGHT = 2;

    static constexpr int FONT_14 = 1;
    static constexpr int FONT_18 = 2;
    static constexpr int FONT_21 = 3;
    static constexpr int FONT_29 = 4;

    static constexpr char FONT_14_FILE[] = "/fonts/Ubuntu-14";
    static constexpr char FONT_18_FILE[] = "/fonts/Ubuntu-18";
    static constexpr char FONT_21_FILE[] = "/fonts/Ubuntu-21";
    static constexpr char FONT_29_FILE[] = "/fonts/Ubuntu-29";

    static constexpr int BG_COLOR          = ILI9341_BLACK;
    static constexpr int FRAME_COLOR       = ILI9341_BLUE;
    static constexpr int TEXT_COLOR        = ILI9341_WHITE;
    static constexpr int TEMPERATURE_COLOR = ILI9341_YELLOW;
    static constexpr int TEMP_MIN_COLOR    = ILI9341_ORANGE;
    static constexpr int HUMIDITY_COLOR    = ILI9341_CYAN;
    static constexpr int PRESSURE_COLOR    = ILI9341_MAGENTA;
    static constexpr int CLOCK_COLOR       = ILI9341_GREEN;
    static constexpr int BATTERY_COLOR     = ILI9341_GREEN;
    static constexpr int BATTERY_LOW_COLOR = ILI9341_RED;
    static constexpr int ANTENNA_COLOR     = ILI9341_DARKCYAN;

    protected:
        TFT_eSPI tft{};
        AgregateLcdData agregateLcdData;

    public:
        void init(void);
        void refresh(void);
        void clockPoints(void);
        void brightness(unsigned int bright);
        void setNetworkState(bool isApMode, int rssi);
        void setBrightReduc();
        void sleep();

    private:
        static Display* _instance;
        static bool _tftOutput(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap);

        bool _forced = true;
        int _loadedFont = 0;
        bool _brightReduc = false;
        int _prevTempColor = 0;
        bool _prevClockPoints = false;
        int _prevWeekday = 10;
        String _prevComfort = " ";
        int _prevTempIn = -40400;
        int _prevTempOut = -40400;
        int _prevHumIn = -40400;
        int _prevHumOut = -40400;
        int _prevPresOut = -40400;
        int _prevIcon = 404;
        String _prevDescr = "";
        int _prevWindSpeed = -404;
        int _prevWindDirection = -1;
        String _prevIPaddress = "";
        int _prevDailyIcon[3] = {404, 404, 404};
        int _prevTempDailyMax[3] = {-40400, -40400, -40400};
        int _prevTempDailyMin[3] = {-40400, -40400, -40400};
        int _prevWindSpeedDaily[3] = {-1, -1, -1};
        const char* _prevAnt = "";
        uint8_t _prevTHour = 0;
        uint8_t _prevTMinute = 0;
        uint8_t _prevDigits[4] = { 99, 99, 99, 99 };
        int _rssi = 404; 
        bool _isApMode = false;
        uint8_t _prevBatLevel = 10;
        String _prevVolt = "";
        unsigned int _prevBright = 40400;

        void _printText(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const String& text, uint8_t font, uint8_t align, uint16_t color);
        void _showImg(uint16_t x, uint16_t y, const char* img);
        void _showTemperature(float temp, uint16_t x, uint16_t y, uint8_t font, uint16_t color);
        void _showHumidity(int hum, uint16_t x, uint16_t y);
        void _showLogo();
        void _showForecastIcons();
        void _showForecastTemps();
        void _showForecastWinds();
        void _showTime();
        void _showWeekday();
        void _showWeekdays();
        void _showAntenna();
        void _drawSkeleton();
        void _showTemperatureInside();
        void _showTemperatureOutside();
        void _showHumidityInside();
        void _showHumidityOutside();
        void _showComfort();
        void _showBatteryLevel();
        void _showVoltageOrPercentage();
        void _showWeatherIcon();
        void _showDescription();
        void _showPressure();
        void _showWindSpeed();
        void _showWindDirection();
        void _showIPaddress();
        unsigned int _getBrightness();
};