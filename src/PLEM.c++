#include "Definicoes.hpp"
#include "GArquivo.hpp"
#include "GLCD.hpp"
#include "LeiturasPLEM.hpp"

// Objetos de Classes 
LiquidCrystal_I2C_STEM lcd(0x27, 16, 2);  
RTC_DS3231 rtc;                            
OneWire oneWire(PIN_GLOBO);               
DallasTemperature sensors(&oneWire);      
Adafruit_AHTX0 aht;                       
SdFat sd;
File32 dataFile;
PLEMOutput outputValues; 

// Variáveis Globais
unsigned long tempsensor = 0;
LCDImpressao estadoLCD = TEMPERATURA; 


void setup()
{
  Serial.begin(115200);

  pinMode(PIN_ENTER, INPUT_PULLUP);
  pinMode(PIN_SET_TIME, INPUT_PULLUP);

  // Inicializa o Display LCD
  lcd.init();
  lcd.backlight();

  // Módulo RTC
  if (!rtc.begin()) {
    lcd.print("RTC nao achado");
    while(1);
  }
  
  // Mostra a hora por 10 segundos no boot
  DateTime now = rtc.now(); 
  imprimeDataHora(&lcd, now.day(), now.month(), now.year(), now.hour(), now.minute());
  
  unsigned long tempoBoot = millis();
  while (millis() - tempoBoot < 10000) {
    if (digitalRead(PIN_ENTER) == LOW) { // Se apertar durante o boot
      delay(50); // debounce
      if (digitalRead(PIN_ENTER) == LOW) {
        inicia_botao(&lcd, &rtc); // Chama o ajuste
        break; // Sai da espera dos 10 segundos e continua ligando
      }
    }
  }

  // Inicializa o SD Card (Pino CS definido no Definicoes.hpp)
  if (!sd.begin(PIN_SD_CS, SD_SCK_MHZ(4))) { // mudei de 16 para 4 devido a truncamentode dados. Mesmo com o SD inserido dava erro
    Cursor(&lcd, 0, 0, true);
    lcd.print("Erro SD Card");
    while (1); 
  }

  // Abre o arquivo e escreve o cabeçalho APENAS com o que você tem
  if (dataFile.open("/PLEMS.CSV", O_WRITE | O_CREAT | O_APPEND)) {
    // Cabeçalho limpo: Data/Hora, Vento, Temp Ar, Humidade, Temp Globo
    dataFile.println("ano;mes;dia;hora;min;sec;vent_ms;tmp_ar;hum;tmp_glb");
    dataFile.close(); // Fecha para garantir a gravação física
  }

  // Inicializa os sensores de temperatura
  sensors.begin();
  aht.begin();
}

void loop()
{
  DateTime now = rtc.now(); 

  // Controle de tempo (Executa a cada 5 segundos)
  if (millis() - tempsensor >= 5000)
  {
    // Realiza as leituras que sobraram
    TempGlb(&outputValues, &sensors);      // Temperatura do Globo (varetinha)
    temperaturahumidade(&outputValues, &aht); // AHTX0 (Ar e Humidade)
    medirVelocidadeVento(&outputValues);    // Rev-C (Anemômetro)

    // Atualiza LCD e salva no SD
    Display(outputValues, &lcd, &estadoLCD);
    
    // Abrir, escrever e fechar é mais seguro para não perder dados
    if (dataFile.open("/PLEMS.CSV", O_WRITE | O_APPEND)) {
       Salva_sd(now, outputValues, &dataFile); 
       dataFile.close(); 
    }

    tempsensor = millis();
  }
}