/*
 * gamificacao.h - Elementos de gamificacao do drone:
 *   1) PONTOS    : 0-100 por ciclo + XP acumulado
 *   2) NIVEIS    : 5 niveis conforme o XP total
 *   3) METAS     : 3 ciclos IDEAIS seguidos => conquista + bonus de XP
 *   4) RANKING   : top 3 melhores pontuacoes (salvo na EEPROM)
 */
#ifndef GAMIFICACAO_H
#define GAMIFICACAO_H

#include <Arduino.h>
#include "avaliacao.h"

struct EventosGamificacao {
  bool    subiuNivel;
  bool    metaCumprida;
  uint8_t posicaoRanking;   // 1..3 se entrou no ranking, 0 se nao
};

void gamifInit();                                        // carrega EEPROM
EventosGamificacao gamifRegistrar(const Resultado &r);   // atualiza XP, nivel, meta, ranking
void gamifZerar();                                       // zera XP, sequencia e ranking

uint16_t gamifXp();
uint8_t  gamifNivel();                                   // 1..5
const __FlashStringHelper* gamifNomeNivel();
uint8_t  gamifSequencia();
uint8_t  gamifRanking(uint8_t pos);                      // pos 0..2

#endif
