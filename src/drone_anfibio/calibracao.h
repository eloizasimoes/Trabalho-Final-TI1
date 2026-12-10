/* calibracao.h - Correcao linear de leituras: valor = bruto * ganho + offset. */
#ifndef CALIBRACAO_H
#define CALIBRACAO_H

#include <Arduino.h>

struct Calibracao {
  float ganho;
  float offset;
};

// Aplica a calibracao a uma leitura bruta.
float aplicarCalibracao(float bruto, const Calibracao &c);

// Calibracao por dois pontos de referencia (ex.: duas solucoes tampao de pH,
// ou dois termometros de referencia): (brutoA -> refA) e (brutoB -> refB).
Calibracao calibrarDoisPontos(float brutoA, float refA, float brutoB, float refB);

#endif
