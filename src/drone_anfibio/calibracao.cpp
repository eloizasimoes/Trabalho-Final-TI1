// ---------------------------------------------------------------------
// CALIBRACAO - valor = bruto * ganho + offset
// ---------------------------------------------------------------------
float calTempGanho = 1.0, calTempOffset = 0.0;
float calPhGanho   = 14.0 / 1023.0, calPhOffset = 0.0;

float aplicarCalibracao(float bruto, float ganho, float offset) {
  return bruto * ganho + offset;
}

// Calibracao por dois pontos de referencia: (brutoA -> refA) e (brutoB -> refB).
void calibrarDoisPontos(float brutoA, float refA, float brutoB, float refB,
                        float &ganho, float &offset) {
  float dBruto = brutoB - brutoA;
  ganho  = (dBruto == 0) ? 1.0 : (refB - refA) / dBruto;
  offset = refA - brutoA * ganho;
}
