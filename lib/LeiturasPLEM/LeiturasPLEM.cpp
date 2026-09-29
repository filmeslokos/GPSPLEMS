#include "LeiturasPLEM.hpp"

void medirVelocidadeVento(PLEMOutput *output) {
  static float vf = 0;
  
  // 1. LÊ OS VALORES REAIS DO ESP (Que vêm grandes, de 0 a 4095)
  int leitura_tmp_esp = analogRead(PINO_ANALOGICO_TMP);
  int leitura_rv_esp = analogRead(PINO_ANALOGICO_RV);
  
  // 2. A TRAPACINHA MATEMÁTICA: Converte para o padrão do fabricante (Arduino 5V / 1023)
  float t = leitura_tmp_esp * 0.165;
  float rv_arduino = leitura_rv_esp * 0.165;

  // 3. FÓRMULA ORIGINAL DO FABRICANTE (Agora ela vai funcionar perfeitamente!)
  float z = (-0.0006*t*t + 1.0727*t + 47.172) * 0.0048828125 - AJUSTE_ZERO_VENTO;
  float w = pow((rv_arduino * 0.0048828125 - z)/0.2300, 2.7265); 

  // Trata erros matemáticos do sensor
  if (isnan(w) || w < 0) {
    w = 0;
  }
  
  vf = 0.8 * vf + 0.2 * w;

      if (abs(w - vf) > 0.7) {
        vf = w; 
      }

  float vel_final = vf * 0.44704; // Multiplicador para m/s
  
  if (vel_final < 0.02) {
    vel_final = 0.0;
  }

  output->velocidadeVento = vel_final;
}


// Função para ler a temperatura do globo
void TempGlb(PLEMOutput *output, DallasTemperature *sensors)
{
    sensors->requestTemperatures();              // Solicita a temperatura do sensor
    output->tempC = sensors->getTempCByIndex(0); // Obtém a temperatura (índice 0 para o primeiro sensor)
}




void temperaturahumidade(PLEMOutput *output, Adafruit_AHTX0 *aht) {
    sensors_event_t humidity, temp;
    aht->getEvent(&humidity, &temp);
    
    float leitura_t = temp.temperature;
    float leitura_h = humidity.relative_humidity;

    static float media_t = -999.0; // valor impossível
    static int media_h = -999.0;

    
    if (media_t == -999.0) {
        media_t = leitura_t;
        media_h = leitura_h;
    }
    // PARÂMETROS DE AJUSTE (é basicamnte uma media movel em que alpha é o multiplicador do valor recem coletado)
    float alpha = 0.15;           
    float limite_salto_t = 0.6;   // Se a temp mudar mais de x°C de uma vez, ele pula direto
    float limite_salto_h = 0.8;   // Se a umidade mudar mais de x% de uma vez, ele pula direto


    // LÓGICA DA TEMPERATURA

    if (abs(leitura_t - media_t) > limite_salto_t) {
        media_t = leitura_t; 
    } else {
        media_t = (alpha * leitura_t) + ((1.0 - alpha) * media_t); 
    }


    // LÓGICA DA UMIDADE

    if (abs(leitura_h - media_h) > limite_salto_h) {
        media_h = leitura_h; 
    } else {
        media_h = (alpha * leitura_h) + ((1.0 - alpha) * media_h); 
    }

    // Salva na sua estrutura de saída
    output->temperatura = media_t ;
    output->humidade = media_h ;
}