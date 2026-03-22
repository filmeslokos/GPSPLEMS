#include "LeiturasPLEM.hpp"

void uv(PLEMOutput *output) {
    const float FATOR_MW = 0.00197;
    float tensaoMV = (analogRead(PINO_UV) * 6000.0) / 1023.0;
    output->uv  = tensaoMV * FATOR_MW ;
}
void medirVelocidadeVento(PLEMOutput *output) {
  static float vf = 0;
  int t = analogRead(PINO_ANALOGICO_TMP);
  float z = (-0.0006*t*t + 1.0727*t + 47.172) * 0.0048828125 - AJUSTE_ZERO_VENTO;
  float w = pow((analogRead(PINO_ANALOGICO_RV)*0.0048828125 - z)/0.2300, 2.7265);
  w = (0.3352 * w - 0.2375);
  if (!isnan(w) && w > 0){
    vf = 0.7 * vf + 0.3 * (2.6531 * w / 2.237);}
  else {
    vf = 0;
  }
  output->velocidadeVento = vf * 0.841;//para a polux 1.7336 * 1.25; para a castor se usa 2.167*0.388=0.841
}
/*void medirVelocidadeVento(PLEMOutput *output) {
  int leituraTMP = analogRead(PINO_ANALOGICO_TMP);
  float leituraRV = analogRead(PINO_ANALOGICO_RV) * 0.0048828125; // Convertendo para Volts

  float tempCtimes100 = (0.005 * pow(leituraTMP, 2)) - (16.862 * leituraTMP) + 9075.4;
  float zeroWind_ADunits = -0.0006 * pow(leituraTMP, 2) + 1.0727 * leituraTMP + 47.172;
  float zeroWind_volts = (zeroWind_ADunits * 0.0048828125) - AJUSTE_ZERO_VENTO;

  float windSpeed_MPH = pow((leituraRV - zeroWind_volts) / 0.2300, 2.7265);
  windSpeed_MPH = (0.3352 * windSpeed_MPH) - 0.2375;

  if (isnan(windSpeed_MPH) || windSpeed_MPH < 0) {
    windSpeed_MPH = 0;
  }
float windSpeed_reg = 2.6531 * windSpeed_MPH/2.237; // Converte para m/s
  output->velocidadeVento = windSpeed_reg; 
}


  @param output struct com os dados salvos

  Sensor CO2


void Co2(PLEMOutput *output)
{
    int co2soma = 0;
    co2soma += analogRead(PIN_CO2);
    output->co2ppm = (co2soma / 10) + 350; // Verificar se é +/-
}*/

/*void Co2(PLEMOutput *output) {
  const float RL = 10.0;
  const float RO = 2081.67 ;
  const float PARA = 110.47;
  const float PARB = -2.862;

  int adc = analogRead(PIN_CO2);
  float razao = ((10230.0 / adc) - 10.0) / RO;
  output->co2ppm = PARA * pow(razao, PARB);
}*/

void Co2(PLEMOutput *output) {
  static float m = 400.0;
  //float p = 110.47 * pow((4.915 / a - 0.004805), -2.862);
  float p = 0.051 * 110.17 * pow((4.069 / analogRead(PIN_CO2) - 0.003977), -2.862);
  //0.051 valor de calibração castor
  //0.4 valor de calibração polux

  m = abs(p - m) > 500 ? p : 0.9 * m + 0.1 * p;
  output->co2ppm = m - 300; // -->SE QUISER DIMUNUIR OU AUMENTAR FAZ AQUI NO m;
  //divide pela metade na polux (*0.48)
  }

// Função para ler a temperatura do globo
void TempGlb(PLEMOutput *output, DallasTemperature *sensors)
{
    sensors->requestTemperatures();              // Solicita a temperatura do sensor
    output->tempC = sensors->getTempCByIndex(0); // Obtém a temperatura (índice 0 para o primeiro sensor)
}

// Função para ler Iluminância
/*void QueHajaLuz(PLEMOutput *output, BH1750 *lightMeter)
{
    output->lux = lightMeter->readLightLevel();
}
*/
// Função para ler Ruído
void Ruido(PLEMOutput *output)
{
int base = analogRead(PIN_RUIDO), maxVar = 0;
  for (int i = 0; i < 100; i++) {
    int var = abs(analogRead(PIN_RUIDO) - base);
    if (var > maxVar) maxVar = var;
    delay(5);
  }
  static float media_dB = 0;
  float dB_atual = (maxVar < 4 ? 38.2 : 34.5) * log(maxVar + 1);
  media_dB = abs(dB_atual - media_dB) > 20 ? dB_atual : 0.75 * media_dB + 0.25 * dB_atual;
  if (abs(dB_atual - media_dB) > 20) { // ajuste o threshold conforme necessário
    media_dB = dB_atual;
  }
  output->dB = (int)media_dB;

}

void temperaturahumidade(PLEMOutput *output, Adafruit_AHTX0 *aht)
{
    sensors_event_t humidity, temp;
    aht->getEvent(&humidity, &temp); // Preenche os objetos "temp" e "humidity" com dados atualizados
    output->temperatura = temp.temperature;
    output->humidade = humidity.relative_humidity ;//+ 7.0; //so bota esse +7 para a polux que estava menor a umidade
}
void GPS(PLEMOutput *output, LiquidCrystal_I2C_STEM *lcd, TinyGPSPlus *gps, SoftwareSerial *gpsSerial)
{
    // Lê todos os bytes disponíveis do GPS
    while (gpsSerial->available() > 0) {
        char c = gpsSerial->read();
        gps->encode(c); // decodifica para o TinyGPSPlus
    }

    // Só atualiza se houver uma nova localização
    if (gps->location.isUpdated()) { //gps->location.isValid() tentar usar
        // Armazena na struct
        output->latitude  = gps->location.lat();
        output->longitude = gps->location.lng();
        output->satelites = gps->satellites.value();

        // Imprime no Serial
        /*
        Serial.print("LAT=");
        Serial.println(output->latitude, 6);

        Serial.print("LON=");
        Serial.println(output->longitude, 6);

        Serial.print("SAT=");
        Serial.println(output->satelites);*/
    }
    if(output->satelites !=0){
        Cursor(lcd, 13, 1, 0); 
        lcd->print("GPS");
        
    }else{
        Cursor(lcd, 12, 1, 0); 
        lcd->print("!GPS");

    }
}