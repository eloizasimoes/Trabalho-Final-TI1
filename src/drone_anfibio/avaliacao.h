/* avaliacao.h - Compara as medias medidas com as faixas ideais e gera os pontos. */
#ifndef AVALIACAO_H
#define AVALIACAO_H

#include <Arduino.h>

struct Medicao {
  float temperatura;
  float ph;
  float luz;
};

struct Resultado {
  uint8_t pontosTemp;
  uint8_t pontosPh;
  uint8_t pontosLuz;
  uint8_t pontos;     // 0-100
  uint8_t classe;     // CLASSE_INADEQUADO / CLASSE_ATENCAO / CLASSE_IDEAL
};

Resultado avaliarMedicao(const Medicao &m);
const __FlashStringHelper* nomeClasse(uint8_t classe);

#endif
