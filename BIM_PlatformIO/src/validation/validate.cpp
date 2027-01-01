#include "./validate.hpp"

/**
 * Validate if temperature is within the normal range
 */
bool Validate::temp(float t) {
    return (t >= -55.0 and t <= 100.0);
}

/**
 * Validate if humidity is within the normal range
 */
bool Validate::hum(float h) {
    return (h >= 0.0 and h <= 100.0);
}

/**
 * Validate if pressure (in hPa) is within the normal range
 */
bool Validate::presHPA(float p) {
    return (p >= 791.0F && p <= 1200.0F);
}

/**
 * Validate if pressure (in mmHg) is within the normal range
 */
bool Validate::presMM(float p) {
    return (p >= 300.0F && p <= 790.0F);
}

/**
 * Validate if pressure (in hPa or in mmHg) is within the normal range
 */
bool Validate::presANY(float p) {
    return presHPA(p) || presMM(p);
}

/**
 * Validate if ambient light is within the normal range
 */
bool Validate::light(float l) {
    return (l >= 0.0 and l <= 120000.0);
}

/**
 * Validate if wind speed is within the normal range
 */
bool Validate::windSpeed(int w) {
    return (w >= 0 and w <= 100);
}

/**
 * Validate if wind direction is within the normal range
 */
bool Validate::windDir(int w) {
    return (w >= 0 and w <= 360.0);
}

/**
 * Validate if analog voltage is within the normal range
 */
bool Validate::volt(float v) {
    return (v >= 0.0 and v <= 3.3);
}

/**
 * Validate if battery voltage is within the normal range
 */
bool Validate::batVolt(float v) {
    return (v >= 0.0 and v <= 12.0);
}

/**
 * Validate if battery level is within the normal range
 */
bool Validate::batLvl(int l) {
    return (l >= 1 and l <= 4);
}

/**
 * Validate if battery percentage is within the normal range
 */
bool Validate::batPercent(int p) {
    return (p >= 0 and p <= 100);
}

/**
 * Validate if voltage from thingspeak is within the normal range
 */
bool Validate::thingVolt(float v) {
    return (v >= 0.0 and v <= 260.0);
}

/*
 * Validate if absolute humidity is within the normal range
 */
bool Validate::absoluteHum(float ah) {
    return ah >= 0.0 && ah <= 60.0;
}

/*
 * Validate if dew point is within the normal range
 */
bool Validate::dewPoint(float dp, float temp) {
    return dp >= -60.0 && dp <= 60.0 && dp <= temp;
}