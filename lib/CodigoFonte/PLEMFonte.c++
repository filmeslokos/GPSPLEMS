// Bibilotecas
#include <Arduino.h>
#include <SD.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <RTClib.h>
#include <DallasTemperature.h>
#include <OneWire.h>
#include <BH1750.h>
#include <Adafruit_AHTX0.h>
#include <TinyGPS++.h>

#define RAIO_METROS 0.105f                  // Circunferência do anemometro digital
#define CIRCUNFERENCIA(raio) 2.0 * raio *PI // Cálculo da circunferência do anemometro digital

// Pino do Esp32
#define PIN_GLOBO 4         // Porta de dados do sensor de temperatura
#define PIN_SD 5            // Porta de dados do leitor SD
#define PIN_RUIDO 34        // Porta de dados do sensor de Luminocência
#define PIN_CO2 35          // Porta de dados do sensor de co2
#define PIN_ANEM_DIGITAL 27 // Porta de dados do anemometro digital
#define RX 16               // RX do ESP32 conectado ao TX do módulo GPS
#define TX 17               // TX do ESP32 conectado ao RX do módulo GPS

// ERROS
#define FILE_ERROR 600

// Obejtos de Classes
File dataFile;                       // Obejto para o módulo Micro_SD
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Obejto para o sensor de LCD
RTC_DS3231 rtc;                      // Obejto para o módulo de Tempo
OneWire oneWire(PIN_GLOBO);          // Obejto para o sensor de Temperatura(Globo)
DallasTemperature sensors(&oneWire); // Obejto para o sensor de Temperatura(Globo)
BH1750 lightMeter;                   // Obejto para o sensor de Luz
Adafruit_AHTX0 aht;                  // Obejto para o sensor Humidade e Temperatura
TinyGPSPlus gps;                     // Obejto para o sensor GPS
HardwareSerial gpsSerial(2);         // Serial2 configurada como interface de comunicação com o GPS

typedef enum __lcd_impressao__
{
  CO2 = 0,
  TEMPERATURA,
  ILUMINANCIA,
  RUIDO_AMBIENTE,
  HUMIDADE,
  VELOCIDADE_VENTO
} LCDImpressao;

typedef struct __plem_output__
{
  int co2ppm = 0;
  float tempC = 0;
  uint16_t lux = 0;
  int dB = 0;
  float temperatura = 0;
  float humidade = 0;
  double longitude = 0;
  double latitude = 0;
  float velocidade = 0;
  int satelites = 0;
  float velocidadeVento = 0;
} PLEMOutput;

// Variaveis Globais
unsigned long tempsensor = 5001;
enum __lcd_impressao__ estadoLCD = CO2;

/////////////////////////////////////////////////////////////////////
// Instanciandos as funções dos Módulos/Sensores

// Micro_SD
void Salva_sd(DateTime now, PLEMOutput output)
{
  dataFile.print(String(now.year()) + ";");             // Ano
  dataFile.print(String(now.month()) + ";");            // Mês
  dataFile.print(String(now.day()) + ";");              // Dia
  dataFile.print(String(now.hour()) + ";");             // Hora
  dataFile.print(String(now.minute()) + ";");           // Minuto
  dataFile.print(String(now.second()) + ";");           // Segundo
  dataFile.print(String(output.latitude, 6) + ";");     // Latitude
  dataFile.print(String(output.longitude, 6) + ";");    // Longitudo
  dataFile.print(String(output.velocidade) + ";");      // Velocidade(km/h)
  dataFile.print(String(output.satelites) + ";");       // Satélite
  dataFile.print(String(output.temperatura) + ";");     // Temperatura do ar
  dataFile.print(String(output.humidade) + ";");        // Umidade do ar
  dataFile.print(String(output.tempC) + ";");           // Temperatura de globo(C)
  dataFile.print(String(output.velocidadeVento) + ";"); // Velocidade do vento(m/s)
  dataFile.print(String(output.co2ppm) + ";");          // Concentração de CO2
  dataFile.print(String(output.lux) + ";");             // Iluminancia
  dataFile.print(String(output.dB) + "\n");             // Ruido Ambiente

  dataFile.flush(); // Garante que os dados sejam gravados no cartão SD
}

// Posiciona o Cursor do Diplay LCD
void Cursor(int linha, int coluna, bool limpar)
{
  if (limpar)
  {
    lcd.clear(); // limpa o display se limpar == 1
  }
  lcd.backlight();
  lcd.setCursor(linha, coluna);
}

// controla o Display LCD
void Display(PLEMOutput output)
{
  Cursor(0, 0, 1);

  switch (estadoLCD)
  {
  case CO2:
    lcd.print("CO2 ambiente: ");
    Cursor(0, 1, 0);
    lcd.print(String(output.co2ppm) + " ppm");
    estadoLCD = TEMPERATURA;
    break;
  case TEMPERATURA:
    lcd.print("Temperatura: ");
    Cursor(0, 1, 0);
    lcd.print(String(output.tempC) + " C");
    estadoLCD = ILUMINANCIA;
    break;
  case ILUMINANCIA:
    lcd.print("Iluminancia: ");
    Cursor(0, 1, 0);
    lcd.print(String(output.lux) + " lux");
    estadoLCD = RUIDO_AMBIENTE;
    break;
  case RUIDO_AMBIENTE:
    lcd.print("Ruido Ambiente: ");
    Cursor(0, 1, 0);
    lcd.print(String(output.dB) + " dB");
    estadoLCD = HUMIDADE;
    break;
  case HUMIDADE:
    lcd.print("Humidade: ");
    Cursor(0, 1, 0);
    lcd.print(String(output.humidade) + " %");
    estadoLCD = VELOCIDADE_VENTO;
    break;
  case VELOCIDADE_VENTO:
    lcd.print("Vel Vento: ");
    Cursor(0, 1, 0);
    lcd.print(String(output.velocidadeVento) + "m/s");
  default:
    estadoLCD = CO2;
  }
}

/*
  @param output struct com os dados salvos

  Sensor CO2
*/
void Co2(PLEMOutput *output)
{
  int co2soma = 0;
  co2soma += analogRead(PIN_CO2);
  output->co2ppm = (co2soma / 10) + 350; // Verificar se é +/-
}

// Função para ler a temperatura do globo
void TempGlb(PLEMOutput *output)
{
  sensors.requestTemperatures();              // Solicita a temperatura do sensor
  output->tempC = sensors.getTempCByIndex(0); // Obtém a temperatura (índice 0 para o primeiro sensor)
}

// Função para ler Iluminância
void QueHajaLuz(PLEMOutput *output)
{
  output->lux = lightMeter.readLightLevel();
}

// Função para ler Ruído
void Ruido(PLEMOutput *output)
{
  int adc = analogRead(PIN_RUIDO); // Verificar se dá pra colocar junto com dB
  output->dB = (adc + 83.2073) / 11.003;
}

void temperaturahumidade(PLEMOutput *output)
{
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity, &temp); // Preenche os objetos "temp" e "humidity" com dados atualizados
  output->temperatura = temp.temperature;
  output->humidade = humidity.relative_humidity;
}

void anemometroDigital(PLEMOutput *output)
{
  /*
  OBS: o barramento do digitalRead não é rápido o suficiente para acompanhar as informações
      para não correr riscos de leituras incorretas será utilizado delays, mesmo que não ideais
  */
  int sinal = digitalRead(PIN_ANEM_DIGITAL);
  int sinalAnterior = sinal;
  float tempoInicial = millis();
  float tempoFinal = 0;
  float velocidade = 0;

  // Delay necessário para esperar desbloquear o buffer do output do read
  delay(1000);
  /*
  Primeira calibração para saber onde começa a circunferência
  */
  while (sinal == sinalAnterior)
  {
    sinal = digitalRead(PIN_ANEM_DIGITAL);
    // passou 5s sem giro
    if (millis() - tempoInicial > 5000)
    {
      output->velocidadeVento = 0;
      return;
    }
  }

  // reseta o tempo inicial
  tempoInicial = millis();

  /*
  O anemometro possui duas áreas em sua cirncunferência, uma de output 0
  e outra de output 1, para contar quanto tempo demora para fazer toda a circunferência
  é preciso esperar ele fazer duas mudanças para cada volta, foi adicionado 3 voltas para
  pegar a média do período
  */
  for (short nMudancas = 0, sinalAnterior = sinal; nMudancas < 6;)
  {
    delay(100);
    // Serial.println(sinal);
    sinal = digitalRead(PIN_ANEM_DIGITAL);
    if (sinal != sinalAnterior)
    {
      nMudancas++;
      sinalAnterior = sinal;
    }

    // passou 5s sem giro
    if (millis() - tempoInicial > 5000)
    {
      output->velocidadeVento = 0;
      return;
    }
  }
  tempoFinal = millis();

  float tempo = ((tempoFinal - tempoInicial) / 1000);
  velocidade = (3.0 * CIRCUNFERENCIA(RAIO_METROS)) / tempo;

  output->velocidadeVento = velocidade;
}

void GPS(PLEMOutput *output)
{

  Cursor(0, 0, 1);
  lcd.print("Triangulando GPS...");
  // Verifica se tá conectado a um satélite
  while (output->satelites == 0)
  {
    while (gpsSerial.available() > 0)
    {
      gps.encode(gpsSerial.read()); // Decodifica os dados recebidos no formato NMEA
    }
    if (gps.location.isUpdated())
    {
      output->satelites = gps.satellites.value();
    }
  }

  while (gpsSerial.available() > 0)
  {
    gps.encode(gpsSerial.read()); // Decodifica os dados recebidos no formato NMEA
    // char c = gpsSerial.read(); // Lê um caractere da serial do GPS
    // Serial.write(c);           // Exibe o caractere diretamente no Monitor Serial
  }

  // Verifica se os dados de localização (latitude e longitude) foram atualizados
  if (gps.location.isUpdated())
  {
    // Atribui os valores de latitude, longitude e satélites às variáveis globais
    output->latitude = gps.location.lat();
    output->longitude = gps.location.lng();
    output->satelites = gps.satellites.value();
    output->velocidade = gps.speed.kmph();
  }
}

// Módulo Micro-SD
int iniciaArquivo()
{
  // Tenta Inicializar o cartão SD
  if (!SD.begin(PIN_SD))
  {
    return FILE_ERROR;
  }

  DateTime diaHoje = rtc.now();
  String arquivoNome = "/PLEM" + diaHoje.day() + '-' + diaHoje.month() + '-' + diaHoje.year();
  arquivoNome = arquivoNome + ".csv";
  bool novoArquivo = SD.exists(arquivoNome);

  // Tenta abrir/criar o arquivo
  if (dataFile)
  {
    if (novoArquivo)
    {
      dataFile = SD.open(arquivoNome, FILE_WRITE);
      // Imprime o Cabeçhalho da planilha
      dataFile.print("Ano;Mes;Dia;Hora;Minuto;Segundo;Latitude(graus);"
                     "Longitude(graus);Velocidade(km/h);Satelites(n);Temperatura do ar(C);"
                     "Umidade do ar(%);Temperatura de globo(C);Velocidade do vento(m/s);"
                     "Concentracao de CO2(ppm);Iluminancia(lux);Ruido Ambiente(db)\n");
    }
    else
    {
      // arquivo já existente para o dia atual
      dataFile = SD.open(arquivoNome, FILE_APPEND);
    }
  }
  else
  {
    return FILE_ERROR;
  }

  return 0;
}

//------------------------------------------------------------------------------------------------

// SETUP E LOOP
void setup()
{
  // Inicia a comunicação Serial
  Serial.begin(9600);

  // Inicializa o Display LCD
  lcd.init();
  lcd.backlight();

  // Módulo RTC
  if (!rtc.begin())
  {
    Cursor(0, 0, 1);
    lcd.print("Erro no RTC!");
    while (1)
      ; // Trava o código se o RTC não for detectado
  }
  // Caso seja preciso redefinir a data
  if (rtc.lostPower())
  {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  if (iniciaArquivo() == FILE_ERROR)
  {
    Cursor(0, 0, 1);
    lcd.print("Erro no arquivo!");
    while (1)
      ; // Trava o código se o SD não for detectado
  }

  // Incializa o Sensor do GPS

  gpsSerial.begin(9600, SERIAL_8N1, RX, TX);
  // Obs fazer código para que o programa só rode se tiver tringulado com setélite

  // Inicializa os sensores de temperatura
  sensors.begin();

  // Inicializa o BH1750(Iluminância)
  lightMeter.begin();

  // Inicializa o anemomentro digital
  pinMode(PIN_ANEM_DIGITAL, INPUT);

  // Verifica se o HC10 ta funcioando
  if (!aht.begin())
  {
    Cursor(0, 0, 1);
    lcd.print("Erro no AHT!");
    delay(5000);
    // while (1); // Caso o sensor não seja detectado, o programa trava por um tempo na mensagem de erro.
  }
}

void loop()
{
  DateTime now = rtc.now(); // Variavel que recebe valor atual de data e hora fornecido pelo RTC
  PLEMOutput outputValues;

  // controla o fluxo de informação dos sensores
  if (millis() - tempsensor >= 5000)
  {
    GPS(&outputValues);
    Co2(&outputValues);
    TempGlb(&outputValues);
    QueHajaLuz(&outputValues);
    Ruido(&outputValues);
    temperaturahumidade(&outputValues);
    anemometroDigital(&outputValues);
    Salva_sd(now, outputValues);

    Display(outputValues);
    tempsensor = millis();
  }
}
