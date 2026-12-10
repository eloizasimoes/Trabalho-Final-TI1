#include "avaliacao.h"
#include "config.h"

// Faixa ideal => peso cheio; faixa toleravel => metade; fora => 0.
static uint8_t pontuarFaixa(float v, float idMin, float idMax,
                            float tolMin, float tolMax, uint8_t peso) {
  if (v >= idMin && v <= idMax) return peso;
  if (v >= tolMin && v <= tolMax) return peso / 2;
  return 0;
}

Resultado avaliarMedicao(const Medicao &m) {
  Resultado r;
  r.pontosTemp = pontuarFaixa(m.temperatura, TEMP_IDEAL_MIN, TEMP_IDEAL_MAX,
                              TEMP_TOL_MIN, TEMP_TOL_MAX, PESO_TEMP);
  r.pontosPh   = pontuarFaixa(m.ph, PH_IDEAL_MIN, PH_IDEAL_MAX,
                              PH_TOL_MIN, PH_TOL_MAX, PESO_PH);
  r.pontosLuz  = pontuarFaixa(m.luz, LUZ_IDEAL_MIN, LUZ_IDEAL_MAX,
                              LUZ_TOL_MIN, LUZ_TOL_MAX, PESO_LUZ);
  r.pontos = r.pontosTemp + r.pontosPh + r.pontosLuz;

  if (r.pontosTemp == 0 || r.pontosPh == 0 || r.pontosLuz == 0) {
    r.classe = CLASSE_INADEQUADO;               // algum parametro fora da tolerancia
  } else if (r.pontosTemp == PESO_TEMP && r.pontosPh == PESO_PH && r.pontosLuz == PESO_LUZ) {
    r.classe = CLASSE_IDEAL;                    // todos na faixa ideal
  } else {
    r.classe = CLASSE_ATENCAO;                  // tolerado, mas fora do ideal
  }
  return r;
}

const __FlashStringHelper* nomeClasse(uint8_t classe) {
  if (classe == CLASSE_IDEAL) return F("IDEAL para a vida aquatica");
  if (classe == CLASSE_ATENCAO) return F("ATENCAO - fora do ideal");
  return F("INADEQUADO para a vida aquatica");
}
