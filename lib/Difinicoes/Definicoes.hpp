#ifndef PLEM_DEFINES
#define PLEM_DEFINES

// Bibilotecas
#include <Arduino.h>
#include <SdFat.h>
#include <SPI.h>
#include <Wire.h>
#include <LiquidCrystal_I2C_STEM.h>
#include <SPI.h>
#include <RTClib.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <BH1750.h>
#include <Adafruit_AHTX0.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

#define RAIO_METROS 0.105f                // Circunferência do anemometro digital
#define CIRCUNFERENCIA(raio) 2.0*raio*PI  // Cálculo da circunferência do anemometro digital

// Pino do Esp32
#define PIN_GLOBO 4         // Porta de dados do sensor de temperatura
#define PIN_SD_CS 10        // Porta de dados do leitor SD
#define PIN_ANEM_DIGITAL 27 // Porta de dados do anemometro digital
#define PIN_RUIDO 2         // Porta de dados do sensor de Luminocência
#define PIN_CO2 3           // Porta de dados do sensor de co2
#define PIN_GPS_RX 2       // RX do Nano conectado ao TX do módulo GPS //obs na mochila original é invertido rx 2 tx3
#define PIN_GPS_TX 3        // TX do Nano conectado ao RX do módulo GPS
#define PINO_ANALOGICO_TMP 0
#define PINO_ANALOGICO_RV 1
#define PINO_UV 7
#define AJUSTE_ZERO_VENTO 0.2f

// ERROS
#define FILE_ERROR 600

typedef struct __plem_output__
{
    short lux = 0;
    short co2ppm = 0;
    short satelites = 0;
    short dB = 0;
    float uv = 0;
    float tempC = 0;
    float temperatura = 0;
    float humidade = 0;
    float velocidadeVento = 0;
    float longitude = 0;
    float latitude = 0;
} PLEMOutput;

#endif