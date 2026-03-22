#ifndef GERENCIADOR_LCD
#define GERENCIADOR_LCD

#include <LiquidCrystal_I2C_STEM.h>

#include "Definicoes.hpp"

typedef enum __lcd_impressao__
{
  CO2 = 0,
  TEMPERATURA,
  ILUMINANCIA,
  RUIDO_AMBIENTE,
  HUMIDADE,
  VELOCIDADE_VENTO,
  UV
} LCDImpressao;

void Display(PLEMOutput output, LiquidCrystal_I2C_STEM* lcd, LCDImpressao* estadoLCD);
void Display_Lt(LiquidCrystal_I2C_STEM *lcd);
void Cursor(LiquidCrystal_I2C_STEM* lcd, int linha, int coluna, bool limpar);
void imprimeDataHora(LiquidCrystal_I2C_STEM *lcd, short dia, short mes, short ano, short hora, short minuto);

#endif