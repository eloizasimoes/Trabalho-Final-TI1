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
