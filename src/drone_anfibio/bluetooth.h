/*
 * bluetooth.h - Comunicacao com o celular (modulo HC-05/HC-06 via SoftwareSerial).
 * Tudo que o drone "fala" e enviado tambem ao Monitor Serial (USB), o que permite
 * testar no Tinkercad/IDE sem o modulo. Comandos aceitos (do celular ou do Monitor Serial):
 *   S = iniciar/reiniciar teste   R = ranking   P = status (XP, nivel)
 *   T = teste de entradas/saidas  Z = zerar jogo   ? = ajuda
 */
#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include <Arduino.h>
#include "avaliacao.h"
#include "gamificacao.h"

void   btInit();
int    btLerComando();     // devolve o caractere em maiusculo, ou -1 se nao houver
Print& saida();            // imprime no Serial (USB) e no Bluetooth ao mesmo tempo

void enviarAjuda();
void enviarStatus();
void enviarRanking();
void enviarRelatorio(const Medicao &m, const Resultado &r, const EventosGamificacao &ev,
                     uint8_t desvios);

#endif
