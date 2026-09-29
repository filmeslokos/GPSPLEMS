#ifndef GERENCIADOR_ARQUIVO
#define GERENCIADOR_ARQUIVO

// Gerenciador do arquivo para o Micro_SD8

#include <Arduino.h>
#include <SPI.h>
#include <RTClib.h>
#include <SdFat.h>
#include "Definicoes.hpp"
#include "GLCD.hpp"

void Salva_sd(DateTime now, PLEMOutput output, File32* dataFile);
void inicia_botao(LiquidCrystal_I2C_STEM *lcd, RTC_DS3231 *rtc);

#endif