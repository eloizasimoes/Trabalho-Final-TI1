#include "filtro.h"

void filtroInit(FiltroMediaMovel &f, uint8_t tam) {
  f.tam = (tam > JANELA_MAX) ? JANELA_MAX : tam;
  filtroReset(f);
}

void filtroReset(FiltroMediaMovel &f) {
  f.idx = 0;
  f.n = 0;
  for (uint8_t i = 0; i < JANELA_MAX; i++) f.buf[i] = 0;
}

float filtroAtualiza(FiltroMediaMovel &f, float valor) {
  f.buf[f.idx] = valor;
  f.idx = (f.idx + 1) % f.tam;
  if (f.n < f.tam) f.n++;
  float soma = 0;
  for (uint8_t i = 0; i < f.n; i++) soma += f.buf[i];
  return soma / f.n;
}

// Ordenacao simples (insertion sort) de 5 valores e retorno do elemento central.
float medianaDe5(float v[5]) {
  for (uint8_t i = 1; i < 5; i++) {
    float chave = v[i];
    int8_t j = i - 1;
    while (j >= 0 && v[j] > chave) { v[j + 1] = v[j]; j--; }
    v[j + 1] = chave;
  }
  return v[2];
}

float lerAnalogicoMediana(uint8_t pino) {
  float v[5];
  for (uint8_t i = 0; i < 5; i++) {
    v[i] = analogRead(pino);
    delay(2);
  }
  return medianaDe5(v);
}
