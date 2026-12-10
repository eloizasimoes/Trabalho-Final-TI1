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
