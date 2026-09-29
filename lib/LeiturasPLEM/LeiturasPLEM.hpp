#ifndef LEITURAS_PLEM
#define LEITURAS_PLEM

#include "Definicoes.hpp"
#include "GLCD.hpp"


void TempGlb(PLEMOutput* output, DallasTemperature* sensors);
void temperaturahumidade(PLEMOutput* output, Adafruit_AHTX0* aht);
void anemometroDigital(PLEMOutput* output);
void medirVelocidadeVento(PLEMOutput* output);

#endif