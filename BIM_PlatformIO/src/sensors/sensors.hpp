#pragma once

#include <Wire.h>
#include <Adafruit_BME280.h> // v2.2.4 https://github.com/adafruit/Adafruit_BME280_Library
#include <Adafruit_BMP085.h> // v1.2.4 https://github.com/adafruit/Adafruit-BMP085-Library
#include "SHT21.h" // https://github.com/markbeee/SHT21
#include "DHTesp.h" // v1.17.0 http://desire.giesecke.tk/index.php/2018/01/30/esp32-dht11/
#include <MAX44009.h> // v1.2.3 https://github.com/dantudose/MAX44009
#include <BH1750.h> // v1.3.0 https://github.com/claws/BH1750
#include <OneWire.h> // v2.3.7 https://github.com/PaulStoffregen/OneWire
#include <DallasTemperature.h> // v3.9.0 https://github.com/milesburton/Arduino-Temperature-Control-Library

#include "../config/config.hpp"
#include "../globals.hpp"
#include "../pinout.hpp"
#include "../state/state.hpp"

#define DS18B20_RESOLUTION    12 /* DS18B20 resolution 9,10,11 or 12 bits */

class Sensors {
    protected:
        OneWire             oneWire;
        DallasTemperature   term;
        DeviceAddress       thermometer;
        SHT21               sht21;
        DHTesp              dht;
        MAX44009            max_light;
        BH1750              lightMeter;
        Adafruit_BMP085     bmp;
        Adafruit_BME280     bme;
        Adafruit_Sensor     *bme_temp;
        Adafruit_Sensor     *bme_pressure;
        Adafruit_Sensor     *bme_humidity;
    
    public:
        static Sensors& getInstance() {
            static Sensors instance;
            return instance;
        }

        Sensors(const Sensors&) = delete;
        void operator=(const Sensors&) = delete;

        void init(void);
        void readTHP(void);
        void readL(void);
        float get_bme280_temp();
        float get_bme280_hum();
        float get_bme280_pres();
        float get_bmp180_temp();
        float get_bmp180_pres();
        float get_sht21_temp();
        float get_sht21_hum();
        float get_dht22_temp();
        float get_dht22_hum();
        float get_ds18b20_temp();
        float get_max44009_light();
        float get_bh1750_light();
        float get_analog_voltage();
        void comfortDevices(bool heater, bool cooler, bool humidifier, bool dehumidifier, bool purifier);
        float absoluteHum(float temp, float hum);
        float dewPoint(float temp, float hum);
        float toMmHg(float pres);
        float toHPa(float pres);

    private:
        Sensors() : 
            oneWire(ONE_WIRE_BUS_PIN), 
            term(&oneWire), 
            lightMeter(0x23), 
            bme_temp(bme.getTemperatureSensor()), 
            bme_pressure(bme.getPressureSensor()), 
            bme_humidity(bme.getHumiditySensor()) 
        { }

        bool _bme280_det = false;
        bool _bmp180_det = false;
        bool _sht21_det = false;
        bool _dht22_det = false;
        bool _ds18b20_det = false;
        bool _max44009_det = false;
        bool _bh1750_det = false;

        void _BME280Init(void);
        void _BMP180Init(void);
        void _SHT21Init(void);
        void _DHT22Init(void);
        void _DS18B20Init(void);
        void _MAX44009Init(void);
        void _BH1750Init(void);

        void _BME280Read(void);
        void _BMP180Read(void);
        void _SHT21Read(void);
        void _DHT22Read(void);
        void _DS18B20Read(void);
        void _MAX44009Read(void);
        void _BH1750Read(void);
        void _AnalogRead(void);
};

inline Sensors& sensors = Sensors::getInstance();