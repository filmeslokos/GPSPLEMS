#include "GArquivo.hpp"

// Gerenciador do arquivo para o Micro_SD

/*
  @param now Classe DateTime com o tempo de agora (ano, mês, dia, hora, minuto, segundo)
  @param output Struct PLEMOutput com os dados da leitura feitos no PLEM (ler mais nas funções de leitura)
  @param dataFile Classe de arquivo para o SD do arduino

  Função responsável por criar um apêndice com os dados lidos pelo PLEM
*/
void inicia_botao(LiquidCrystal_I2C_STEM *lcd, RTC_DS3231 *rtc) {
  Serial.println("Menu de ajuste iniciado!");
  pinMode(PIN_ENTER, INPUT_PULLUP);
  pinMode(PIN_SET_TIME, INPUT_PULLUP);

  DateTime agora = rtc->now();
  short d = agora.day(), m = agora.month(), a = agora.year();
  short hh = agora.hour(), mm = agora.minute();
  
  short *valores[] = {&d, &m, &a, &hh, &mm};
  short limites[] = {31, 12, 2030, 23, 59};
  short minimos[] = {1, 1, 2024, 0, 0};
  const char* nomes[] = {"Dia:", "Mes:", "Ano:", "Hora:", "Min:"};

  for (int i = 0; i < 5; i++) {
    
    // --- O TRUQUE ESTÁ AQUI ---
    // Espera soltar o botão (enquanto estiver LOW, fica parado aqui)
    while (digitalRead(PIN_ENTER) == LOW); 
    delay(100); // Pequena pausa para evitar ruidos
    // --------------------------

    lcd->clear();
    lcd->setCursor(0, 0);
    lcd->print("Ajustar ");
    lcd->print(nomes[i]);

    // Agora sim, espera o PRÓXIMO clique
    while (digitalRead(PIN_ENTER) == HIGH) { 
      lcd->setCursor(0, 1);
      
      if (*valores[i] < 10 && i != 2) lcd->print('0'); 
      lcd->print(*valores[i]);
      lcd->print("   Ajustar(+)");

      if (digitalRead(PIN_SET_TIME) == LOW) {
        *valores[i] += 1;
        if (*valores[i] > limites[i]) *valores[i] = minimos[i];
        delay(250); // Aumentei um pouco o delay para não pular números
      }
    }
    Serial.print("Valor definido para ");
    Serial.print(nomes[i]);
    Serial.println(*valores[i]);
  }

  // Ao final, grava no RTC
  rtc->adjust(DateTime(a, m, d, hh, mm, 0));
  lcd->clear();
  lcd->print("Hora Salva!");
  delay(1000);
}

void Salva_sd(DateTime now, PLEMOutput output, File32* dataFile)
{

  const char csv = ';';
  // Ano; Mês; Dia; Hora; Minuto; Segundo]
  
  dataFile->print(now.year());
  dataFile->write(csv);
  dataFile->print(now.month());
  dataFile->write(csv);
  dataFile->print(now.day());
  dataFile->write(csv);
  
  dataFile->print(now.hour());
  dataFile->write(csv);
  dataFile->print(now.minute());
  dataFile->write(csv);
  dataFile->print(now.second());
  dataFile->write(csv);
  
  dataFile->print(output.velocidadeVento);
  dataFile->print(csv);
  dataFile->print(output.temperatura);
  dataFile->print(csv);
  dataFile->print(output.humidade);
  dataFile->print(csv);
  dataFile->println(output.tempC);
  dataFile->flush(); // Garante que os dados sejam gravados no cartão SD
}

