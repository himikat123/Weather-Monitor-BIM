#include <Arduino.h>

#include "./sensors.hpp"
#include "../config/config.hpp"
#include "../globals.hpp"
#include "../pinout.hpp"

/**
 * Initialize all sensors
 */
void Sensors::init(void) {
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    _BME280Init();
    _BMP180Init();
    _SHT21Init();
    _MAX44009Init();
    _BH1750Init();
    _DS18B20Init();
    Serial.println(SEPARATOR);
    Serial.println("Sensors initialization");
    Serial.printf("%s %s%s\r\n", "DS18B20:  ", _ds18b20_det ? "" : "NOT ", "Detected");
    Serial.printf("%s %s%s\r\n", "BME280:   ", _bme280_det ? "" : "NOT ", "Detected");
    Serial.printf("%s %s%s\r\n", "BMP180:   ", _bmp180_det ? "" : "NOT ", "Detected");
    Serial.printf("%s %s%s\r\n", "SHT21:    ", _sht21_det ? "" : "NOT ", "Detected");
    Serial.printf("%s %s%s\r\n", "MAX44009: ", _max44009_det ? "" : "NOT ", "Detected");
    Serial.printf("%s %s%s\r\n", "BH1750:   ", _bh1750_det ? "" : "NOT ", "Detected");
}

/**
 * Reads all Temperature, Humidity and Pressure sensors
 */
void Sensors::readTHP(void) {
    _BME280Read();
    _BMP180Read();
    _SHT21Read();
    _DS18B20Read();
    if(config.sleep() > 0) _BatteryRead();
}

/**
 * Reads all Light sensors
 */
void Sensors::readL(void) {
    _MAX44009Read();
    _BH1750Read();
    _AnalogRead();
}

void Sensors::sleep(void) {
    if(_bme280_det) {
        bme.setSampling(Adafruit_BME280::MODE_SLEEP);
    }
    if(_bh1750_det) {
        Wire.beginTransmission(0x23);
        Wire.write(0x00); // BH1750 Power Down
        Wire.endTransmission();
    }
}

/*
 * Calculate absolute humidity
 */
float Sensors::absoluteHum(float temp, float hum) {
    if(hum <= 0.0f || temp < -100.0f || temp > 100.0f) return 40400.0f;
    float sat = 6.112 * exp((17.67 * temp) / (temp + 243.5));
    float vap = sat * (hum / 100.0);
    float abs = (2.1674 * vap / (273.15 + temp)) * 100;

    return abs;
}

/*
 * Calculate dew point
 */
float Sensors::dewPoint(float temp, float hum) {
    if(hum <= 0.0f || temp < -100.0f || temp > 100.0f) return 40400.0f;
    const float a = 17.67, b = 243.5;
  
    float alpha = log(hum / 100.0) + (a * temp) / (b + temp);
    float dp = (b * alpha) / (a - alpha);

    return dp;
}

/*
 * Convert hPa to mmHg
 */
float Sensors::toMmHg(float pres) {
    return pres * 0.750062F;
}

/*
 * Convert mmHg to hPa
 */
float Sensors::toHPa(float pres) {
    return pres * 1.333224F;
}