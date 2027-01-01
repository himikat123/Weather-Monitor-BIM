#pragma once
#include <Arduino.h>

/* English, Deutsch, Русский, Polski, Українська, Български, Español */
static const char mmTxt[7][8] PROGMEM  = {"mm", "mm", "мм", "mm", "мм", "мм", "mm"};
static const char hpaTxt[7][8] PROGMEM = {"hPa", "hPa", "гПа", "hPa", "гПа", "гПа", "hPa"};
static const char msTxt[7][8] PROGMEM  = {"m/s", "m/s", "м/с", "m/s", "м/с", "м/с", "m/s"};
static const char gpmTxt[7][8] PROGMEM = {"g/m³", "g/m³", "г/м³", "g/m³", "г/м³", "г/м³", "g/m³"};
static const char vTxt[7][8] PROGMEM   = {"V", "V", " В", "V", " В", " В", "V"};
static const char unknownTxt[] PROGMEM = "--";