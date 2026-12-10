#include "calibracao.h"

float aplicarCalibracao(float bruto, const Calibracao &c) {
  return bruto * c.ganho + c.offset;
}

Calibracao calibrarDoisPontos(float brutoA, float refA, float brutoB, float refB) {
  Calibracao c;
  float dBruto = brutoB - brutoA;
  c.ganho  = (dBruto == 0) ? 1.0 : (refB - refA) / dBruto;
  c.offset = refA - brutoA * c.ganho;
  return c;
}
