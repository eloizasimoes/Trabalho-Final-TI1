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
