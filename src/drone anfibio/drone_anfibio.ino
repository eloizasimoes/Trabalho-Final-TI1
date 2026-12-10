/*
 * =====================================================================
 *  DRONE ANFIBIO - Monitoramento Ecologico de Agua Doce Gamificado
 *  Projeto Integrador P4 - TI I Programacao 2026/2 - PUC Minas
 * =====================================================================
 *  ODS: 6, 14, 15, 5 e 10.
 *
 *  Fluxo: ESPERA -> TESTANDO (10 s) -> RESULTADO
 *         (botao ou 'S' no Monitor Serial reinicia o teste)
 *
 *  Comandos (Monitor Serial):
 *    S = iniciar/reiniciar teste     R = ranking
 *    P = status (XP, nivel, meta)    T = teste de entradas/saidas
 *    Z = zerar jogo                  ? = ajuda
 * =====================================================================
 */

#include <EEPROM.h>
#include <SoftwareSerial.h>

// CONFIGURACOES

// Declaracao dos pinos
const uint8_t PIN_LDR       = A0;   // fotorresistor (claridade)
const uint8_t PIN_PH        = A1;   // potenciometro que simula o pH
const uint8_t PIN_TEMP      = A2;   // sensor de temperatura TMP36
const uint8_t PIN_LDR_CAL   = A3;   // potenciometro de calibracao do LDR
const uint8_t PIN_ECHO      = 2;    // HC-SR04 echo
const uint8_t PIN_TRIG      = 3;    // HC-SR04 trig
const uint8_t PIN_BUZZER    = 4;
const uint8_t PIN_MOTOR_N   = 5;    // motor CC (-)  PWM
const uint8_t PIN_MOTOR_P   = 6;    // motor CC (+)  PWM
const uint8_t PIN_BOTAO     = 7;    // botao (INPUT_PULLUP)
const uint8_t PIN_LED_VERDE = 8;
const uint8_t PIN_LED_AZUL  = 9;    // PWM
const uint8_t PIN_LED_VERM  = 10;   // PWM
const uint8_t PIN_BT_RX     = 11;   // Arduino RX <- TXD do HC-05
const uint8_t PIN_BT_TX     = 12;   // Arduino TX -> RXD do HC-05 (usar divisor de tensao)

const unsigned long BAUD_SERIAL = 9600UL;   // Monitor Serial (USB)
const unsigned long BAUD_BT     = 9600UL;   // HC-05/HC-06 (padrao)

// Tempos (ms)
const unsigned long DURACAO_TESTE_MS       = 10000UL;
const unsigned long INTERVALO_AMOSTRA_MS   = 500UL;
const unsigned long INTERVALO_DISTANCIA_MS = 100UL;
const unsigned long TEMPO_RECUO_MS         = 600UL;
const unsigned long DEBOUNCE_MS            = 40UL;

// Navegacao
const float   DISTANCIA_LIMITE_CM = 20.0;
const float   DISTANCIA_MAX_CM    = 400.0;
const uint8_t VEL_CRUZEIRO        = 150;
const uint8_t VEL_RECUO           = 120;

// Filtragem
const uint8_t JANELA_MAX  = 8;
const uint8_t JANELA_AGUA = 8;
const uint8_t JANELA_DIST = 3;

// Faixas para vida em agua doce (AJUSTAVEIS)
const float TEMP_IDEAL_MIN = 20.0, TEMP_IDEAL_MAX = 28.0;
const float TEMP_TOL_MIN   = 15.0, TEMP_TOL_MAX   = 32.0;
const float PH_IDEAL_MIN   = 6.5,  PH_IDEAL_MAX   = 8.5;
const float PH_TOL_MIN     = 6.0,  PH_TOL_MAX     = 9.0;
const float LUZ_IDEAL_MIN  = 50.0, LUZ_IDEAL_MAX  = 100.0;
const float LUZ_TOL_MIN    = 25.0, LUZ_TOL_MAX    = 100.0;

// Pesos da pontuacao (somam 100)
const uint8_t PESO_TEMP = 34, PESO_PH = 33, PESO_LUZ = 33;

// Gamificacao
const uint8_t  META_SEQUENCIA = 3;
const uint8_t  BONUS_META     = 50;
const uint16_t XP_NIVEL[5]    = {0, 150, 350, 600, 900};
const uint8_t  TAM_RANKING    = 3;

// Classes de resultado
const uint8_t CLASSE_INADEQUADO = 0;
const uint8_t CLASSE_ATENCAO    = 1;
const uint8_t CLASSE_IDEAL      = 2;

// Estados (0 = espera, 1 = testando, 2 = resultado)
const uint8_t ESPERA    = 0;
const uint8_t TESTANDO  = 1;
const uint8_t RESULTADO = 2;

// ---------------------------------------------------------------------
// FILTRO - media movel (4 filtros: temperatura, pH, luz, distancia)
// ---------------------------------------------------------------------
const uint8_t F_TEMP = 0, F_PH = 1, F_LUZ = 2, F_DIST = 3;

float   filtroBuf[4][8];
uint8_t filtroTam[4];
uint8_t filtroIdx[4];
uint8_t filtroN[4];

void filtroReset(uint8_t id) {
  filtroIdx[id] = 0;
  filtroN[id] = 0;
  for (uint8_t i = 0; i < JANELA_MAX; i++) filtroBuf[id][i] = 0;
}

void filtroInit(uint8_t id, uint8_t tam) {
  filtroTam[id] = (tam > JANELA_MAX) ? JANELA_MAX : tam;
  filtroReset(id);
}

float filtroAtualiza(uint8_t id, float valor) {
  filtroBuf[id][filtroIdx[id]] = valor;
  filtroIdx[id] = (filtroIdx[id] + 1) % filtroTam[id];
  if (filtroN[id] < filtroTam[id]) filtroN[id]++;
  float soma = 0;
  for (uint8_t i = 0; i < filtroN[id]; i++) soma += filtroBuf[id][i];
  return soma / filtroN[id];
}

// Insertion sort de 5 valores e retorno do elemento central (mediana).
float medianaDe5(float v[5]) {
  for (uint8_t i = 1; i < 5; i++) {
    float chave = v[i];
    int8_t j = i - 1;
    while (j >= 0 && v[j] > chave) { v[j + 1] = v[j]; j--; }
    v[j + 1] = chave;
  }
  return v[2];
}

float lerAnalogicoMediana(uint8_t pino) {
  float v[5];
  for (uint8_t i = 0; i < 5; i++) {
    v[i] = analogRead(pino);
    delay(2);
  }
  return medianaDe5(v);
}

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

// ---------------------------------------------------------------------
// SENSORES
// ---------------------------------------------------------------------
void sensoresInit() {
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BOTAO, INPUT_PULLUP);
  filtroInit(F_TEMP, JANELA_AGUA);
  filtroInit(F_PH,   JANELA_AGUA);
  filtroInit(F_LUZ,  JANELA_AGUA);
  filtroInit(F_DIST, JANELA_DIST);
}

void sensoresReiniciarFiltros() {
  filtroReset(F_TEMP);
  filtroReset(F_PH);
  filtroReset(F_LUZ);
  filtroReset(F_DIST);
}

float lerTemperaturaC() {
  float adc    = lerAnalogicoMediana(PIN_TEMP);
  float tensao = adc * (5.0 / 1023.0);
  float graus  = (tensao - 0.5) * 100.0;           // TMP36: 10 mV/grau, 500 mV a 0 C
  graus = aplicarCalibracao(graus, calTempGanho, calTempOffset);
  return filtroAtualiza(F_TEMP, graus);
}

float lerPh() {
  float adc = lerAnalogicoMediana(PIN_PH);
  float ph  = aplicarCalibracao(adc, calPhGanho, calPhOffset);
  return filtroAtualiza(F_PH, ph);
}

float lerLuzPercent() {
  float adc = lerAnalogicoMediana(PIN_LDR);
  // O potenciometro A3 define o valor de ADC que equivale a 100 % de claridade.
  float adcMax = map(analogRead(PIN_LDR_CAL), 0, 1023, 200, 1023);
  float pct = constrain(adc * 100.0 / adcMax, 0.0, 100.0);
  return filtroAtualiza(F_LUZ, pct);
}

float lerDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  long duracao = pulseIn(PIN_ECHO, HIGH, 25000UL);   // timeout ~4 m
  float cm = (duracao == 0) ? DISTANCIA_MAX_CM : duracao * 0.0343 / 2.0;
  if (cm > DISTANCIA_MAX_CM) cm = DISTANCIA_MAX_CM;
  return filtroAtualiza(F_DIST, cm);
}

bool botaoPressionado() {
  static bool estavaPressionado = false;
  static unsigned long tMudanca = 0;
  bool agora = (digitalRead(PIN_BOTAO) == LOW);      // pull-up: LOW = pressionado
  if (agora != estavaPressionado && millis() - tMudanca > DEBOUNCE_MS) {
    tMudanca = millis();
    estavaPressionado = agora;
    if (agora) return true;                          // so na borda de descida
  }
  return false;
}

// ---------------------------------------------------------------------
// ATUADORES - motor CC (PWM), LED RGB e buzzer
// ---------------------------------------------------------------------
void motorParar() {
  digitalWrite(PIN_MOTOR_P, LOW);
  digitalWrite(PIN_MOTOR_N, LOW);
}

void ledCor(bool vermelho, bool verde, bool azul) {
  digitalWrite(PIN_LED_VERM,  vermelho ? HIGH : LOW);
  digitalWrite(PIN_LED_VERDE, verde    ? HIGH : LOW);
  digitalWrite(PIN_LED_AZUL,  azul     ? HIGH : LOW);
}

void ledApagar() {
  ledCor(false, false, false);
}

void atuadoresInit() {
  pinMode(PIN_MOTOR_N, OUTPUT);
  pinMode(PIN_MOTOR_P, OUTPUT);
  pinMode(PIN_LED_VERM, OUTPUT);
  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_LED_AZUL, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  motorParar();
  ledApagar();
}

void motorFrente(uint8_t velocidade) {
  digitalWrite(PIN_MOTOR_N, LOW);
  analogWrite(PIN_MOTOR_P, velocidade);
}

void motorRecuar(uint8_t velocidade) {
  digitalWrite(PIN_MOTOR_P, LOW);
  analogWrite(PIN_MOTOR_N, velocidade);
}

void ledAzulBrilho(uint8_t brilho) {
  analogWrite(PIN_LED_AZUL, brilho);
}

void ledAzulRespirar() {
  unsigned long t = millis() % 2000UL;               // periodo de 2 s
  uint8_t b = (t < 1000UL) ? (t * 255UL / 1000UL) : ((2000UL - t) * 255UL / 1000UL);
  digitalWrite(PIN_LED_VERM, LOW);
  digitalWrite(PIN_LED_VERDE, LOW);
  analogWrite(PIN_LED_AZUL, b);
}

void buzzerBip(unsigned int freq, unsigned int duracaoMs) {
  tone(PIN_BUZZER, freq, duracaoMs);
  delay(duracaoMs + 40);
}

void buzzerResultado(uint8_t classe) {
  if (classe == CLASSE_IDEAL) {              // duas notas ascendentes
    buzzerBip(880, 150);
    buzzerBip(1320, 250);
  } else if (classe == CLASSE_ATENCAO) {     // um bipe medio
    buzzerBip(660, 300);
  } else {                                   // tres bipes graves
    for (uint8_t i = 0; i < 3; i++) buzzerBip(300, 200);
  }
}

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

// ---------------------------------------------------------------------
// GAMIFICACAO (tudo na RAM): pontos, 5 niveis, meta de 3 ciclos IDEAIS
// seguidos e ranking top 3.
// ---------------------------------------------------------------------
uint8_t  ranking[3];
uint16_t xpTotal   = 0;
uint8_t  sequencia = 0;

// Eventos do ultimo registro
bool    evSubiuNivel = false;
bool    evMetaCumprida = false;
uint8_t evPosicaoRanking = 0;   // 1..3 se entrou no ranking, 0 se nao

// Mapa da EEPROM: [0] assinatura | [1..3] ranking | [4..5] XP total
const uint8_t ASSINATURA = 0xA5;
const int END_ASSIN = 0, END_RANK = 1, END_XP = 4;

void gamifSalvar() {
  EEPROM.update(END_ASSIN, ASSINATURA);
  for (uint8_t i = 0; i < TAM_RANKING; i++) EEPROM.update(END_RANK + i, ranking[i]);
  EEPROM.update(END_XP,     xpTotal & 0xFF);
  EEPROM.update(END_XP + 1, xpTotal >> 8);
}

void gamifZerar() {
  for (uint8_t i = 0; i < TAM_RANKING; i++) ranking[i] = 0;
  xpTotal = 0;
  sequencia = 0;
  gamifSalvar();
}

void gamifInit() {
  if (EEPROM.read(END_ASSIN) != ASSINATURA) {        // primeira execucao
    gamifZerar();
    return;
  }
  for (uint8_t i = 0; i < TAM_RANKING; i++) ranking[i] = EEPROM.read(END_RANK + i);
  xpTotal = EEPROM.read(END_XP) | ((uint16_t)EEPROM.read(END_XP + 1) << 8);
  sequencia = 0;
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

// Usa o resultado do ciclo (rPontos, rClasse) e preenche os eventos ev...
void gamifRegistrar() {
  evSubiuNivel = false;
  evMetaCumprida = false;
  evPosicaoRanking = 0;

  uint8_t  nivelAntes = gamifNivel();
  uint16_t ganho = rPontos;

  // Meta: ciclos IDEAIS consecutivos
  if (rClasse == CLASSE_IDEAL) {
    sequencia++;
    if (sequencia >= META_SEQUENCIA) {
      evMetaCumprida = true;
      ganho += BONUS_META;
      sequencia = 0;
    }
  } else {
    sequencia = 0;
  }

  xpTotal += ganho;
  evSubiuNivel = (gamifNivel() > nivelAntes);

  // Ranking: insere em ordem decrescente
  if (rPontos > 0 && rPontos > ranking[TAM_RANKING - 1]) {
    int8_t pos = TAM_RANKING - 1;
    while (pos > 0 && rPontos > ranking[pos - 1]) {
      ranking[pos] = ranking[pos - 1];
      pos--;
    }
    ranking[pos] = rPontos;
    evPosicaoRanking = pos + 1;
  }
  gamifSalvar();
}

uint16_t gamifXp()        { return xpTotal; }
uint8_t  gamifSequencia() { return sequencia; }
uint8_t  gamifRanking(uint8_t pos) { return (pos < TAM_RANKING) ? ranking[pos] : 0; }

// ---------------------------------------------------------------------
// BLUETOOTH - comunicacao com o celular (HC-05/HC-06)
// Tudo que o drone "fala" vai ao Monitor Serial (USB) e ao Bluetooth.
// ---------------------------------------------------------------------
SoftwareSerial bt(PIN_BT_RX, PIN_BT_TX);

// Print "duplo": cada byte vai para o USB e para o Bluetooth.
class SaidaDupla : public Print {
 public:
  size_t write(uint8_t c) {
    Serial.write(c);
    bt.write(c);
    return 1;
  }
};
SaidaDupla saidaDupla;

void btInit() {
  bt.begin(BAUD_BT);
  bt.listen();
}

Print& saida() { return saidaDupla; }

int btLerComando() {
  int c = -1;
  if (bt.available()) c = bt.read();
  else if (Serial.available()) c = Serial.read();
  if (c == '\n' || c == '\r' || c == ' ') return -1;
  if (c >= 'a' && c <= 'z') c -= 32;                 // maiusculo
  return c;
}

void enviarAjuda() {
  saida().println(F("--- COMANDOS ---"));
  saida().println(F("S: iniciar/reiniciar teste"));
  saida().println(F("R: ranking   P: status"));
  saida().println(F("T: teste de entradas/saidas"));
  saida().println(F("Z: zerar jogo   ?: ajuda"));
}

void enviarStatus() {
  saida().println(F("--- STATUS ---"));
  saida().print(F("Nivel ")); saida().print(gamifNivel()); saida().print(F(": ")); saida().println(gamifNomeNivel());
  saida().print(F("XP total: ")); saida().println(gamifXp());
  saida().print(F("Meta: ")); saida().print(gamifSequencia()); saida().print(F("/")); saida().print(META_SEQUENCIA);
  saida().println(F(" ciclos ideais seguidos"));
}

void enviarRanking() {
  saida().println(F("--- RANKING (melhores pontuacoes) ---"));
  for (uint8_t i = 0; i < TAM_RANKING; i++) {
    saida().print(i + 1); saida().print(F("o: ")); saida().print(gamifRanking(i)); saida().println(F(" pts"));
  }
}

void enviarRelatorio(float temp, float ph, float luz, uint8_t desvios) {
  saida().println(F("=== RELATORIO DO CICLO ==="));
  saida().print(F("Temperatura media: ")); saida().print(temp, 1); saida().print(F(" C  (")); saida().print(rPontosTemp); saida().println(F(" pts)"));
  saida().print(F("pH medio: "));          saida().print(ph, 1);   saida().print(F("  ("));   saida().print(rPontosPh);   saida().println(F(" pts)"));
  saida().print(F("Claridade media: "));   saida().print(luz, 0);  saida().print(F(" %  (")); saida().print(rPontosLuz);  saida().println(F(" pts)"));
  saida().print(F("Obstaculos desviados: ")); saida().println(desvios);
  saida().print(F("RESULTADO: ")); saida().println(nomeClasse(rClasse));
  saida().print(F("PONTOS DO CICLO: ")); saida().print(rPontos); saida().println(F("/100"));
  saida().print(F("Nivel ")); saida().print(gamifNivel()); saida().print(F(" - ")); saida().print(gamifNomeNivel());
  saida().print(F(" | XP ")); saida().println(gamifXp());
  if (evSubiuNivel)   saida().println(F("** SUBIU DE NIVEL! **"));
  if (evMetaCumprida) { saida().print(F("** META CUMPRIDA: ")); saida().print(META_SEQUENCIA); saida().print(F(" ciclos ideais! +")); saida().print(BONUS_META); saida().println(F(" XP **")); }
  if (evPosicaoRanking > 0) { saida().print(F("** ENTROU NO RANKING: ")); saida().print(evPosicaoRanking); saida().println(F("o lugar **")); }
  saida().println(F("Envie S (ou aperte o botao) para novo teste."));
}

// ---------------------------------------------------------------------
// DIAGNOSTICO - teste de todas as entradas e saidas (comando T)
// ---------------------------------------------------------------------
void testeEntradasSaidas() {
  saida().println(F("=== TESTE DE ENTRADAS E SAIDAS ==="));

  // Entradas
  sensoresReiniciarFiltros();
  saida().print(F("Temperatura: "));   saida().print(lerTemperaturaC(), 1); saida().println(F(" C"));
  saida().print(F("pH (simulado): ")); saida().println(lerPh(), 1);
  saida().print(F("Claridade: "));     saida().print(lerLuzPercent(), 0);   saida().println(F(" %"));
  saida().print(F("Distancia: "));     saida().print(lerDistanciaCm(), 0);  saida().println(F(" cm"));
  saida().print(F("Botao: "));
  if (digitalRead(PIN_BOTAO) == LOW) saida().println(F("PRESSIONADO"));
  else                               saida().println(F("SOLTO"));

  // Saidas
  saida().println(F("LED vermelho")); ledCor(true, false, false);  delay(500);
  saida().println(F("LED verde"));    ledCor(false, true, false);  delay(500);
  saida().println(F("LED azul"));     ledCor(false, false, true);  delay(500);
  ledApagar();

  saida().println(F("Buzzer"));       buzzerBip(1000, 200);

  saida().println(F("Motor: frente")); motorFrente(VEL_CRUZEIRO); delay(600);
  saida().println(F("Motor: re"));     motorRecuar(VEL_RECUO);    delay(600);
  motorParar();

  saida().println(F("=== FIM DO TESTE ==="));
}

// ---------------------------------------------------------------------
// PROGRAMA PRINCIPAL
// ---------------------------------------------------------------------
uint8_t estado = ESPERA;

// Variaveis do ciclo de teste
unsigned long tInicio, tUltAmostra, tUltDistancia, tFimRecuo;
bool     recuando;
uint8_t  desvios;
uint16_t nAmostras;
float    somaTemp, somaPh, somaLuz;

// Zera os acumuladores e inicia uma nova sequencia de testes.
void iniciarTeste() {
  sensoresReiniciarFiltros();
  somaTemp = somaPh = somaLuz = 0;
  nAmostras = 0;
  desvios = 0;
  recuando = false;
  tInicio = tUltAmostra = tUltDistancia = millis();

  ledCor(false, false, true);              // LED azul fixo: testes em andamento
  motorFrente(VEL_CRUZEIRO);
  estado = TESTANDO;
  saida().println(F(">>> Teste iniciado (10 s)"));
}

// Calcula as medias, avalia, pontua e sinaliza o resultado.
void finalizarTeste() {
  motorParar();
  ledApagar();

  float mTemp = somaTemp / nAmostras;
  float mPh   = somaPh   / nAmostras;
  float mLuz  = somaLuz  / nAmostras;

  avaliarMedicao(mTemp, mPh, mLuz);
  gamifRegistrar();

  if (rClasse == CLASSE_IDEAL)        ledCor(false, true, false);   // verde
  else if (rClasse == CLASSE_ATENCAO) ledCor(true, true, false);    // amarelo
  else                                ledCor(true, false, false);   // vermelho

  buzzerResultado(rClasse);
  enviarRelatorio(mTemp, mPh, mLuz, desvios);
  estado = RESULTADO;
}

// Navegacao: desvia de obstaculos com o ultrassonico (nao bloqueante).
void atualizarNavegacao(unsigned long agora) {
  if (agora - tUltDistancia >= INTERVALO_DISTANCIA_MS) {
    tUltDistancia = agora;
    float d = lerDistanciaCm();
    if (!recuando && d < DISTANCIA_LIMITE_CM) {
      recuando = true;
      tFimRecuo = agora + TEMPO_RECUO_MS;
      desvios++;
      motorRecuar(VEL_RECUO);
    }
  }
  if (recuando && agora >= tFimRecuo) {
    recuando = false;
    motorFrente(VEL_CRUZEIRO);
  }
}

// Amostragem dos sensores da agua (filtrados e calibrados).
void atualizarAmostragem(unsigned long agora) {
  if (agora - tUltAmostra >= INTERVALO_AMOSTRA_MS) {
    tUltAmostra = agora;
    float t = lerTemperaturaC();
    float p = lerPh();
    float l = lerLuzPercent();
    somaTemp += t; somaPh += p; somaLuz += l;
    nAmostras++;

    saida().print(F("T="));    saida().print(t, 1);
    saida().print(F(" pH="));  saida().print(p, 1);
    saida().print(F(" Luz=")); saida().print(l, 0); saida().println(F("%"));
  }
}

// Interpreta os comandos recebidos do Monitor Serial.
void tratarComando(int cmd, bool &pedirInicio) {
  switch (cmd) {
    case 'S': pedirInicio = true; break;
    case 'R': enviarRanking(); break;
    case 'P': enviarStatus(); break;
    case 'T': if (estado != TESTANDO) testeEntradasSaidas(); break;
    case 'Z': gamifZerar(); saida().println(F("Jogo zerado.")); break;
    case '?': enviarAjuda(); break;
    default:  break;
  }
}

void setup() {
  Serial.begin(BAUD_SERIAL);
  btInit();
  sensoresInit();
  atuadoresInit();
  gamifInit();
  saida().println(F("=== DRONE ANFIBIO - Monitoramento Ecologico ==="));
  enviarStatus();
  saida().println(F("Aperte o botao ou envie S para iniciar. ? = ajuda"));
}

void loop() {
  bool pedirInicio = botaoPressionado();
  int cmd = btLerComando();
  if (cmd != -1) tratarComando(cmd, pedirInicio);

  if (pedirInicio) {                       // botao/'S' reinicia em qualquer estado
    iniciarTeste();
    return;
  }

  if (estado == ESPERA) {
    ledAzulRespirar();                     // PWM: LED azul "respirando"
  } else if (estado == TESTANDO) {
    unsigned long agora = millis();
    atualizarNavegacao(agora);
    atualizarAmostragem(agora);
    if (agora - tInicio >= DURACAO_TESTE_MS && nAmostras > 0) finalizarTeste();
  }
  // RESULTADO: mantem o LED do resultado ate novo pedido
}
