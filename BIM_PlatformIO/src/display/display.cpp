#include <Arduino.h>

#include "./display.hpp"

#include <TFT_eSPI.h>

#include <TJpg_Decoder.h> // v1.0.8 https://github.com/Bodmer/TJpg_Decoder

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
  if(y >= tft.height()) return 0;
  tft.pushImage(x, y, w, h, bitmap);
  return 1;
}

/**
 * Display and fonts initialisation
 */
void Display::init(void) {
  bool font_missing = false;
  if(LittleFS.exists(String(FONT_14_FILE) + ".vlw") == false) font_missing = true;
  if(LittleFS.exists(String(FONT_18_FILE) + ".vlw") == false) font_missing = true;
  if(LittleFS.exists(String(FONT_21_FILE) + ".vlw") == false) font_missing = true;
  if(LittleFS.exists(String(FONT_29_FILE) + ".vlw") == false) font_missing = true;
  if(font_missing) {
    Serial.println("Font missing in LittleFS, did you upload it?");
    while(1) yield();
  }
  
  tft.begin();
  tft.setRotation(3);

  tft.setSwapBytes(true);
  TJpgDec.setJpgScale(1);
  TJpgDec.setCallback(tft_output);
  
  tft.fillScreen(0);
  _drawSkeleton();

  pinMode(TFT_BACKLIGHT, OUTPUT);
  brightness(128);
}

/**
 * Display refresh
 * @param bright - display backlight brightness
 */
void Display::refresh(unsigned int bright) {
  if(_prevBright != bright) {
    float r = 100 * log10(2) / log10(255);
    brightness(round(pow(2, (bright / r))));
    _prevBright = bright;
  }

  _showTime(config.clock_format() > 1 ? hour() : hourFormat12(), minute());
  clockPoints();
  int wd = weekday();
  _showWeekday(lang.weekdayShortName(wd));
  _showBatteryLevel();
  _showVoltagePercentageDateAbsHumDewPoint();
  _showAntenna();
  
  _showComfort(global.comfort);
  _showTemperatureInside(_getTemp(config.display_source_tempIn_sens(), config.display_source_tempIn_thing()));
  _showHumidityInside(_getHum(config.display_source_humIn_sens(), config.display_source_humIn_thing()));

  _showWeatherIcon(weather.get_currentIcon(), weather.get_isDay());
  _showDescription(weather.get_description());
  _showTemperatureOutside(_getTemp(config.display_source_tempOut_sens(), config.display_source_tempOut_thing()));
  _showHumidityOutside(_getHum(config.display_source_humOut_sens(), config.display_source_humOut_thing()));
  _showPressure(_getPres());
  _showWindSpeed(weather.get_currentWindSpeed());
  _showWindDirection(weather.get_currentWindDir());
  _showIPaddress();
  
  _showForecast(0, 0, weather.get_dailyIcon(0), weather.get_dailyDayTemp(0), weather.get_dailyNightTemp(0), weather.get_dailyWindSpeed(0), lang.weekdayShortName(wd));
  if(++wd > 7) wd = 1;
  _showForecast(106, 1, weather.get_dailyIcon(1), weather.get_dailyDayTemp(1), weather.get_dailyNightTemp(1), weather.get_dailyWindSpeed(1), lang.weekdayShortName(wd));
  if(++wd > 7) wd = 1;
  _showForecast(212, 2, weather.get_dailyIcon(2), weather.get_dailyDayTemp(2), weather.get_dailyNightTemp(2), weather.get_dailyWindSpeed(2), lang.weekdayShortName(wd));
}

/**
 * Display refresh
 */
void Display::refresh() {
  refresh(_prevBright);
}


/**
 * Get temperature according to settings
 * @param sens temperature source
 * @param thing thinspeak field number
 * @return temperature
 */
float Display::_getTemp(unsigned int sens, unsigned int thing) {
  float temp = 40400.0;

  switch(sens) {
    case 1: temp = weather.get_currentTemp(config.weather_temp_corr()); break;  // temperature from weather forecast
    case 2:                                                                     // temperature from thingspeak// temperature from thingspeak
      if(now() - thingspeak.get_updated() < config.thingspeakReceive_expire() * 60)
        temp = thingspeak.get_field(thing);
      break;
    case 3: temp = sensors.get_bme280_temp(config.bme280_temp_corr()); break;   // temperature from BME280
    case 4: temp = sensors.get_bmp180_temp(config.bmp180_temp_corr()); break;   // temperature from BMP180
    case 5: temp = sensors.get_sht21_temp(config.sht21_temp_corr()); break;     // temperature from SHT21
    case 6: temp = sensors.get_dht22_temp(config.dht22_temp_corr()); break;     // temperature from DHT22
    case 7: temp = sensors.get_ds18b20_temp(config.ds18b20_temp_corr()); break; // temperature from DS18B20
    default: ; break;
  }

  return temp;
}

/**
 * Get humidity according to settings
 * @param sens humidity source
 * @param thing thinspeak field number
 * @return humidity
 */
int Display::_getHum(unsigned int sens, unsigned int thing) {
  float hum = 40400.0;

  switch(sens) {
    case 1: hum = weather.get_currentHum(config.weather_hum_corr()); break; // humudity from weather forecast
    case 2:                                                                 // humidity from thingspeak
      if(now() - thingspeak.get_updated() < config.thingspeakReceive_expire() * 60)
        hum = thingspeak.get_field(thing);
      break;
    case 3: hum = sensors.get_bme280_hum(config.bme280_hum_corr()); break;  // humidity from BME280
    case 4: hum = sensors.get_sht21_hum(config.sht21_hum_corr()); break;    // humidity from SHT21
    case 5: hum = sensors.get_dht22_hum(config.dht22_hum_corr()); break;    // humidity from DHT22
    default: ; break;
  }
  return round(hum);
}

/**
 * Get pressure according to settings
 * @return pressure
 */
float Display::_getPres(void) {
  float pres = 40400.0;

  switch(config.display_source_presOut_sens()) {
    case 1: pres = sensors.presLocal(weather.get_currentPres(0.0), config.weather_pres_corr()); break; // pressure from weather forecast
    case 2:
      if(now() - thingspeak.get_updated() < config.thingspeakReceive_expire() * 60)                    // pressure from thingspeak
        pres = thingspeak.get_field(config.display_source_presOut_thing());
      break;
    case 3: pres = sensors.presLocal(sensors.get_bme280_pres(0.0), config.bme280_pres_corr()); break;  // pressure from BME280
    case 4: pres = sensors.presLocal(sensors.get_bmp180_pres(0.0), config.bmp180_pres_corr()); break;  // pressure from BMP180
    default: ; break;
  }

  if(config.display_source_presOut_sens() == 2) {
    if(sensors.checkPresHPA(pres)) { 
      if(config.units_pres() == 0) pres = sensors.hPaToMM(pres);
    }
    else if(sensors.checkPresMM(pres)) {
      if(config.units_pres() == 1) pres = sensors.mmToHPA(pres);
    }
  }

  return pres;
}

/**
 * Change backlight brightness
 */
void Display::brightness(unsigned int bright) {
  if(bright < 1024) analogWrite(TFT_BACKLIGHT, bright);
}
