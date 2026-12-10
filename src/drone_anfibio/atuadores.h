/* atuadores.h - Motor CC (PWM), LED RGB e buzzer. */
#ifndef ATUADORES_H
#define ATUADORES_H

#include <Arduino.h>

void atuadoresInit();

void motorFrente(uint8_t velocidade);   // PWM 0-255 (saida analogica)
void motorRecuar(uint8_t velocidade);
void motorParar();

void ledCor(bool vermelho, bool verde, bool azul);   // saidas digitais
void ledAzulBrilho(uint8_t brilho);                  // PWM
void ledAzulRespirar();                              // efeito "respiracao" em espera
void ledApagar();

void buzzerBip(unsigned int freq, unsigned int duracaoMs);  // bloqueante (curto)
void buzzerResultado(uint8_t classe);                        // padrao sonoro por classe

#endif
