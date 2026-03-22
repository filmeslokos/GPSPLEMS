#include "GArquivo.hpp"

// Gerenciador do arquivo para o Micro_SD

/*
  @param now Classe DateTime com o tempo de agora (ano, mês, dia, hora, minuto, segundo)
  @param output Struct PLEMOutput com os dados da leitura feitos no PLEM (ler mais nas funções de leitura)
  @param dataFile Classe de arquivo para o SD do arduino

  Função responsável por criar um apêndice com os dados lidos pelo PLEM
*/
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

  dataFile->print(output.latitude,6);
  dataFile->print(csv);
  dataFile->print(output.longitude,6);
  dataFile->print(csv);
  
  dataFile->print(output.velocidadeVento);
  dataFile->print(csv);
  dataFile->print(output.temperatura);
  dataFile->print(csv);
  dataFile->print(output.humidade);
  dataFile->print(csv);
  dataFile->print(output.uv);
  dataFile->print(csv);
  dataFile->print(output.co2ppm);
  dataFile->print(csv);
  dataFile->print(output.dB);
  dataFile->print(csv);
  dataFile->println(output.tempC);
  dataFile->flush(); // Garante que os dados sejam gravados no cartão SD
}