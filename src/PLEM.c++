// Inclusão de bibliotecas próprias
#include "Definicoes.hpp"
#include "GArquivo.hpp"
#include "GLCD.hpp"
#include "LeiturasPLEM.hpp"

// Obejtos de Classes 
LiquidCrystal_I2C_STEM lcd(0x27, 16, 2);  // Obejto para o sensor de LCD
RTC_DS3231 rtc;                           // Obejto para o módulo de Tempo
OneWire oneWire(PIN_GLOBO);               // Obejto para o sensor de Temperatura(Globo)
DallasTemperature sensors(&oneWire);      // Obejto para o sensor de Temperatura(Globo)
//BH1750 lightMeter;                        // Obejto para o sensor de Luz
Adafruit_AHTX0 aht;                       // Obejto para o sensor Humidade e Temperatura
TinyGPSPlus gps;                          // Obejto para o sensor GPS
SoftwareSerial gpsSerial(PIN_GPS_RX, PIN_GPS_TX);              // Serial2 configurada como interface de comunicação com o GPS
SdFat sd;
File32 dataFile;
PLEMOutput outputValues; // Colocar no Global pq ta reiniciando as variaveis

// Variaveis Globais
unsigned long tempsensor = 0;
LCDImpressao estadoLCD = CO2;


// SETUP E LOOP
void setup()
{
  // Inicia a comunicação Serial
  //Serial.begin(9600);

  // Inicializa o Display LCD
  lcd.init();
  lcd.backlight();
  
  // Módulo RTC
  rtc.begin();
  
  DateTime now = rtc.now(); 
  imprimeDataHora(&lcd, now.day(),now.month(),now.year(),now.hour(),now.minute());
  delay(10000);
  

  if (!sd.begin(PIN_SD_CS)) {
    Cursor(&lcd, 0, 0, 1);
    lcd.print("Err file");
    while (1); // Trava o código se o SD não for detectado
  }

  dataFile.open("/PLEMS.CSV", O_WRITE | O_CREAT | O_APPEND);
  dataFile.write("ano;mes;dia;hora;min;sec;lat;lon;vent_ms;tmp;hum;uv;co2;db;tmp_glb\n");;

  // Incializa o Sensor do GPS
  gpsSerial.begin(9600);

  // Incializa o Sensor de Iluminância
  //lightMeter.begin();
  
  // Inicializa os sensores de temperatura
  sensors.begin();
  aht.begin();
}

void loop()
{
  DateTime now = rtc.now(); // Valor atual de data e hora fornecido pelo RTC

  // controla o fluxo de informação dos sensores
  if (millis() - tempsensor >= 5000)
{
   Co2(&outputValues);
   TempGlb(&outputValues, &sensors);
   //QueHajaLuz(&outputValues, &lightMeter);
   Ruido(&outputValues);
   temperaturahumidade(&outputValues, &aht);
   medirVelocidadeVento(&outputValues);
   uv(&outputValues);
   Display(outputValues, &lcd, &estadoLCD);
   Salva_sd(now, outputValues, &dataFile); 
   //tempsensor = millis();
   tempsensor += 5000;
  }

  //retirar a obrigação do GPS
  GPS(&outputValues, &lcd, &gps, &gpsSerial); //Não funciona dentro do if de controle de tempo
}


