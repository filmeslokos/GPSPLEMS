#include "GLCD.hpp"

// Posiciona o Cursor do Diplay LCD
void Cursor(LiquidCrystal_I2C_STEM *lcd, int linha, int coluna, bool limpar)
{
  if (limpar)
  {
    lcd->clear(); // limpa o display se limpar == 1
  }
  lcd->backlight();
  lcd->setCursor(linha, coluna);
}


// controla o Display LCD

void Display(PLEMOutput output, LiquidCrystal_I2C_STEM *lcd, LCDImpressao *estadoLCD)
{
  Cursor(lcd, 0, 0, true);

  switch (*estadoLCD)
  {
  case CO2:
    lcd->print("CO2");
    Cursor(lcd, 0, 1, false);
    lcd->print((output.co2ppm));
    Cursor(lcd, 4, 1, false);
    lcd->print("ppm");
    *estadoLCD = TEMPERATURA;
    break;
  case TEMPERATURA:
    lcd->print("Temp");
    Cursor(lcd, 0, 1, false);
    lcd->print((output.temperatura));
    Cursor(lcd, 6, 1, false);
    lcd->print("C");
    *estadoLCD = RUIDO_AMBIENTE;
    break;
  case RUIDO_AMBIENTE:
    lcd->print("Ruido");
    Cursor(lcd, 0, 1, false);
    lcd->print((output.dB));
     Cursor(lcd, 4, 1, false);
    lcd->print("dB");
    *estadoLCD = HUMIDADE;
    break;
  case HUMIDADE:
    lcd->print("Hum");
    Cursor(lcd, 0, 1, false);
    lcd->print((output.humidade));
     Cursor(lcd, 4, 1, false);
    lcd->print("%");
    *estadoLCD = VELOCIDADE_VENTO;
    break;
  case VELOCIDADE_VENTO:
    lcd->print("Vel Vento");
    Cursor(lcd, 0, 1, false);
    lcd->print((output.velocidadeVento));
    Cursor(lcd, 6, 1, false);
    lcd->print("m/s");
    *estadoLCD = UV;
    break;
    
    case UV:
    lcd->print("UV");
    Cursor(lcd, 0, 1, false);
    lcd->print(output.uv,2);
    Cursor(lcd, 5, 1, false);
    lcd->print("W/cm^2");
  default:
    *estadoLCD = CO2;
  }
}

/*
void imprimeDataHora(LiquidCrystal_I2C_STEM *lcd, short dia, short mes, short ano, short hora, short minuto) {
  Cursor(lcd, 0, 0, true); // Limpa e posiciona no início

  if (dia < 10) lcd->print('0');
  lcd->print(dia); // dia

  Cursor(lcd, 2, 0, false);
  lcd->print('/');

  if (mes < 10) lcd->print('0');
  lcd->print(mes); // mês

  Cursor(lcd, 5, 0, false);
  lcd->print('/');

  lcd->print(ano); // ano

  Cursor(lcd, 10, 0, false);
  lcd->print(' ');

  if (hora < 10) lcd->print('0');
  lcd->print(hora); // hora

  Cursor(lcd, 13, 0, false);
  lcd->print(':');

  if (minuto < 10) lcd->print('0');
  lcd->print(minuto); // minuto
}

*/
void imprimeDataHora(LiquidCrystal_I2C_STEM *lcd, short dia, short mes, short ano, short hora, short minuto) {
  Cursor(lcd, 0, 0, true); // Limpa e posiciona no início da segunda linha

  if (dia < 10) lcd->print('0');
  lcd->print(dia);
  lcd->print('/');

  if (mes < 10) lcd->print('0');
  lcd->print(mes);
  lcd->print('/');

  lcd->print(ano);
  lcd->print(' ');

  if (hora < 10) lcd->print('0');
  lcd->print(hora);
  lcd->print(':');

  if (minuto < 10) lcd->print('0');
  lcd->print(minuto);
}
