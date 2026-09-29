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
#include <Adafruit_AHTX0.h>

// Pino do Esp32
#define PIN_GLOBO 4         // Porta de dados do sensor de temperatura
#define PIN_SD_CS 5        // Porta de dados do leitor SD
#define PINO_ANALOGICO_TMP 36
#define PINO_ANALOGICO_RV 39
#define PIN_ENTER 32
#define PIN_SET_TIME 14
#define AJUSTE_ZERO_VENTO 0.2f

// ERROS
#define FILE_ERROR 600

typedef struct __plem_output__
{
    float tempC = 0;
    float temperatura = 0;
    float humidade = 0;
    float velocidadeVento = 0;
} PLEMOutput;

#endif