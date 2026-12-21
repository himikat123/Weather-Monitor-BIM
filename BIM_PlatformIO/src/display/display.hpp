#pragma once

#include <TFT_eSPI.h> // 2.5.0 https://github.com/Bodmer/TFT_eSPI
#include <TJpg_Decoder.h> // v1.0.8 https://github.com/Bodmer/TJpg_Decoder

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
  if(y >= tft.height()) return 0;
  tft.pushImage(x, y, w, h, bitmap);
  return 1;
}

class Display {
    static constexpr int LEFT = 0;
    static constexpr int CENTER = 1;
    static constexpr int RIGHT = 2;

    static constexpr int FONT_14 = 0;
    static constexpr int FONT_18 = 1;
    static constexpr int FONT_21 = 2;
    static constexpr int FONT_29 = 3;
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

    public:
        void init(void);
        void refresh(unsigned int bright);
        void refresh(void);
        void clockPoints(void);
        void brightness(unsigned int bright);

    private:
        int _loadedFont = 0;
        int _prevTempColor = 0;
        bool _prevClockPoints = false;
        int _prevTime = -1;
        String _prevWeekday = "";
        unsigned int _prevComfort = 0; 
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
        String _prevDailyWeekday[3] = {"", "", ""};
        int _prevDailyIcon[3] = {404, 404, 404};
        int _prevTempDailyMax[3] = {-40400, -40400, -40400};
        int _prevTempDailyMin[3] = {-40400, -40400, -40400};
        int _prevWindSpeedDaily[3] = {-1, -1, -1};
        int _prevAnt = 0;
        bool _prevApMode = false;
        bool _prevNetConnected = true;
        unsigned int _prevBatLevel = 10;
        float _prevVolt = -40400.00;
        int _prevPercent = -40400;
        float _prevThingBat = 40400.00;
        unsigned int _prevBright = 40400;

        void _showImg(uint16_t x, uint16_t y, const char* img);
        void _showTime(uint8_t hr, uint8_t mn);
        void _showWeekday(const String& wd);
        void _showAntenna(void);
        void _drawSkeleton(void);
        void _showTemperature(float temp, uint16_t x, uint16_t y, uint8_t font, uint16_t color);
        void _showTemperatureInside(float temp);
        void _showTemperatureOutside(float temp);
        void _showHumidity(int hum, uint16_t x, uint16_t y);
        void _showHumidityInside(int hum);
        void _showHumidityOutside(int hum);
        void _showComfort(unsigned int comfort);
        void _printText(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const String& text, uint8_t font, uint8_t align, uint16_t color);
        void _showBatteryLevel(void);
        void _showVoltageOrPercentage(float v, int prc);
        void _showAbsoluteHumidity(float temp, float hum);
        void _showDewPoint(float temp, float hum);
        void _showVoltagePercentageDateAbsHumDewPoint(void);
        void _showWeatherIcon(unsigned int icon, bool isDay);
        void _showDescription(const String& description);
        void _showPressure(float pres);
        void _showWindSpeed(int8_t windSpeed);
        void _showWindDirection(int windDirection);
        void _showIPaddress();
        void _showForecast(uint16_t x, uint8_t num, int icon, float tempMax, float tempMin, float wind, const String& wd);

        float _getTemp(unsigned int sens, unsigned int thing);
        int _getHum(unsigned int sens, unsigned int thing);
        float _getPres(void);
};