/* filtro.h - Filtragem de sinais: mediana de 5 e media movel. */
#ifndef FILTRO_H
#define FILTRO_H

#include <Arduino.h>
#include "config.h"

struct FiltroMediaMovel {
  float   buf[JANELA_MAX];
  uint8_t tam;     // tamanho da janela (<= JANELA_MAX)
  uint8_t idx;     // proxima posicao a escrever
  uint8_t n;       // quantidade de valores validos
};

void  filtroInit(FiltroMediaMovel &f, uint8_t tam);
void  filtroReset(FiltroMediaMovel &f);
float filtroAtualiza(FiltroMediaMovel &f, float valor);   // devolve a media da janela
float medianaDe5(float v[5]);                              // remove picos isolados
float lerAnalogicoMediana(uint8_t pino);                   // 5 leituras ADC -> mediana

#endif
