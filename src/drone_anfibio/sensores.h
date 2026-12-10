/* sensores.h - Leitura, filtragem e calibracao de todas as entradas. */
#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>

void  sensoresInit();
void  sensoresReiniciarFiltros();   // chamar no inicio de cada ciclo de teste

float lerTemperaturaC();   // TMP36: mediana + media movel + calibracao
float lerPh();             // potenciometro (simula pH 0-14)
float lerLuzPercent();     // LDR 0-100 %, sensibilidade ajustada pelo potenciometro A3
float lerDistanciaCm();    // HC-SR04 com filtro; sem eco => distancia maxima

bool  botaoPressionado();  // true uma unica vez por clique (debounce + borda)

#endif
