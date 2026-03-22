#ifndef LEITURAS_PLEM
#define LEITURAS_PLEM

#include "Definicoes.hpp"
#include "GLCD.hpp"

void Co2(PLEMOutput* output);
void TempGlb(PLEMOutput* output, DallasTemperature* sensors);
void QueHajaLuz(PLEMOutput* output, BH1750* lightMeter);
void Ruido(PLEMOutput* output);
void temperaturahumidade(PLEMOutput* output, Adafruit_AHTX0* aht);
void anemometroDigital(PLEMOutput* output);
void medirVelocidadeVento(PLEMOutput* output);
void uv(PLEMOutput *output);
void GPS(PLEMOutput* output, LiquidCrystal_I2C_STEM* lcd, TinyGPSPlus *gps, SoftwareSerial *gpsSerial);

#endif