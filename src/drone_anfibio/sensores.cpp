#include "sensores.h"
#include "config.h"
#include "filtro.h"
#include "calibracao.h"

static FiltroMediaMovel fTemp, fPh, fLuz, fDist;

// Calibracoes padrao (ajustar com medidas reais):
//  - TMP36: ganho 1, offset 0 (somar/subtrair erro medido com termometro de referencia)
//  - pH simulado: 0 -> pH 0 e 1023 -> pH 14. Com sensor real, usar calibrarDoisPontos
//    com solucoes tampao pH 4 e pH 7 e substituir esta estrutura.
static Calibracao calTemp = {1.0, 0.0};
static Calibracao calPh   = {14.0 / 1023.0, 0.0};

static const float DISTANCIA_MAX_CM = 400.0;

void sensoresInit() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BOTAO, INPUT_PULLUP);
  filtroInit(fTemp, JANELA_AGUA);
  filtroInit(fPh,   JANELA_AGUA);
  filtroInit(fLuz,  JANELA_AGUA);
  filtroInit(fDist, JANELA_DIST);
}

void sensoresReiniciarFiltros() {
  filtroReset(fTemp);
  filtroReset(fPh);
  filtroReset(fLuz);
  filtroReset(fDist);
}

float lerTemperaturaC() {
  float adc = lerAnalogicoMediana(PIN_TEMP);
  float tensao = adc * (5.0 / 1023.0);
  float graus = (tensao - 0.5) * 100.0;               // TMP36: 10 mV/grau, 500 mV a 0 C
  graus = aplicarCalibracao(graus, calTemp);
  return filtroAtualiza(fTemp, graus);
}

float lerPh() {
  float adc = lerAnalogicoMediana(PIN_PH);
  float ph = aplicarCalibracao(adc, calPh);
  return filtroAtualiza(fPh, ph);
}

float lerLuzPercent() {
  float adc = lerAnalogicoMediana(PIN_LDR);
  // O potenciometro A3 define o valor de ADC que equivale a 100 % de claridade.
  float adcMax = map(analogRead(PIN_LDR_CAL), 0, 1023, 200, 1023);
  float pct = constrain(adc * 100.0 / adcMax, 0.0, 100.0);
  return filtroAtualiza(fLuz, pct);
}

float lerDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long duracao = pulseIn(PIN_ECHO, HIGH, 25000UL);     // timeout ~4 m
  float cm = (duracao == 0) ? DISTANCIA_MAX_CM : duracao * 0.0343 / 2.0;
  if (cm > DISTANCIA_MAX_CM) cm = DISTANCIA_MAX_CM;
  return filtroAtualiza(fDist, cm);
}

bool botaoPressionado() {
  static bool estavaPressionado = false;
  static unsigned long tMudanca = 0;
  bool agora = (digitalRead(PIN_BOTAO) == LOW);        // pull-up: LOW = pressionado
  if (agora != estavaPressionado && millis() - tMudanca > DEBOUNCE_MS) {
    tMudanca = millis();
    estavaPressionado = agora;
    if (agora) return true;                            // so na borda de descida
  }
  return false;
}
