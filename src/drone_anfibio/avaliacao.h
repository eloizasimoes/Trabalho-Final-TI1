// ---------------------------------------------------------------------
// AVALIACAO - compara as medias com as faixas ideais e gera pontos
// Faixa ideal => peso cheio; toleravel => metade; fora => 0.
// O resultado fica nas variaveis globais rPontos..., rClasse.
// ---------------------------------------------------------------------
uint8_t rPontosTemp = 0, rPontosPh = 0, rPontosLuz = 0, rPontos = 0, rClasse = 0;

uint8_t pontuarFaixa(float v, float idMin, float idMax,
                     float tolMin, float tolMax, uint8_t peso) {
  if (v >= idMin && v <= idMax) return peso;
  if (v >= tolMin && v <= tolMax) return peso / 2;
  return 0;
}

void avaliarMedicao(float temp, float ph, float luz) {
  rPontosTemp = pontuarFaixa(temp, TEMP_IDEAL_MIN, TEMP_IDEAL_MAX,
                             TEMP_TOL_MIN, TEMP_TOL_MAX, PESO_TEMP);
  rPontosPh   = pontuarFaixa(ph, PH_IDEAL_MIN, PH_IDEAL_MAX,
                             PH_TOL_MIN, PH_TOL_MAX, PESO_PH);
  rPontosLuz  = pontuarFaixa(luz, LUZ_IDEAL_MIN, LUZ_IDEAL_MAX,
                             LUZ_TOL_MIN, LUZ_TOL_MAX, PESO_LUZ);
  rPontos = rPontosTemp + rPontosPh + rPontosLuz;

  if (rPontosTemp == 0 || rPontosPh == 0 || rPontosLuz == 0) {
    rClasse = CLASSE_INADEQUADO;             // algum parametro fora da tolerancia
  } else if (rPontosTemp == PESO_TEMP && rPontosPh == PESO_PH && rPontosLuz == PESO_LUZ) {
    rClasse = CLASSE_IDEAL;                  // todos na faixa ideal
  } else {
    rClasse = CLASSE_ATENCAO;                // tolerado, mas fora do ideal
  }
}

const __FlashStringHelper* nomeClasse(uint8_t classe) {
  if (classe == CLASSE_IDEAL)   return F("IDEAL para a vida aquatica");
  if (classe == CLASSE_ATENCAO) return F("ATENCAO - fora do ideal");
  return F("INADEQUADO para a vida aquatica");
}
