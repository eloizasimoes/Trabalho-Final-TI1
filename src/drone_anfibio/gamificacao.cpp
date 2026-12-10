#include "gamificacao.h"
#include "config.h"
#include <EEPROM.h>

// Mapa da EEPROM: [0] assinatura | [1..3] ranking | [4..5] XP total
static const uint8_t ASSINATURA = 0xA5;
static const int END_ASSIN = 0, END_RANK = 1, END_XP = 4;

static uint8_t  ranking[TAM_RANKING];
static uint16_t xpTotal = 0;
static uint8_t  sequencia = 0;

static void salvar() {
  EEPROM.update(END_ASSIN, ASSINATURA);
  for (uint8_t i = 0; i < TAM_RANKING; i++) EEPROM.update(END_RANK + i, ranking[i]);
  EEPROM.update(END_XP,     xpTotal & 0xFF);
  EEPROM.update(END_XP + 1, xpTotal >> 8);
}

void gamifInit() {
  if (EEPROM.read(END_ASSIN) != ASSINATURA) {            // primeira execucao
    gamifZerar();
    return;
  }
  for (uint8_t i = 0; i < TAM_RANKING; i++) ranking[i] = EEPROM.read(END_RANK + i);
  xpTotal = EEPROM.read(END_XP) | ((uint16_t)EEPROM.read(END_XP + 1) << 8);
  sequencia = 0;
}

void gamifZerar() {
  for (uint8_t i = 0; i < TAM_RANKING; i++) ranking[i] = 0;
  xpTotal = 0;
  sequencia = 0;
  salvar();
}

uint8_t gamifNivel() {
  uint8_t nivel = 1;
  for (uint8_t i = 1; i < 5; i++) if (xpTotal >= XP_NIVEL[i]) nivel = i + 1;
  return nivel;
}

const __FlashStringHelper* gamifNomeNivel() {
  switch (gamifNivel()) {
    case 1:  return F("Plancton");
    case 2:  return F("Girino");
    case 3:  return F("Peixe");
    case 4:  return F("Tartaruga");
    default: return F("Guardiao do Rio");
  }
}

EventosGamificacao gamifRegistrar(const Resultado &r) {
  EventosGamificacao ev = {false, false, 0};
  uint8_t nivelAntes = gamifNivel();
  uint16_t ganho = r.pontos;

  // Meta: ciclos IDEAIS consecutivos
  if (r.classe == CLASSE_IDEAL) {
    sequencia++;
    if (sequencia >= META_SEQUENCIA) {
      ev.metaCumprida = true;
      ganho += BONUS_META;
      sequencia = 0;
    }
  } else {
    sequencia = 0;
  }

  xpTotal += ganho;
  ev.subiuNivel = (gamifNivel() > nivelAntes);

  // Ranking: insere em ordem decrescente
  if (r.pontos > 0 && r.pontos > ranking[TAM_RANKING - 1]) {
    int8_t pos = TAM_RANKING - 1;
    while (pos > 0 && r.pontos > ranking[pos - 1]) {
      ranking[pos] = ranking[pos - 1];
      pos--;
    }
    ranking[pos] = r.pontos;
    ev.posicaoRanking = pos + 1;
  }
  salvar();
  return ev;
}

uint16_t gamifXp()        { return xpTotal; }
uint8_t  gamifSequencia() { return sequencia; }
uint8_t  gamifRanking(uint8_t pos) { return (pos < TAM_RANKING) ? ranking[pos] : 0; }
