#include "bluetooth.h"
#include "config.h"
#include <SoftwareSerial.h>

static SoftwareSerial bt(PIN_BT_RX, PIN_BT_TX);

// Print "duplo": cada byte vai para o USB e para o Bluetooth.
class SaidaDupla : public Print {
 public:
  size_t write(uint8_t c) override {
    Serial.write(c);
    bt.write(c);
    return 1;
  }
};
static SaidaDupla saidaDupla;

void btInit() {
  bt.begin(9600);              // velocidade padrao do HC-05/HC-06
  bt.listen();
}

Print& saida() { return saidaDupla; }

int btLerComando() {
  int c = -1;
  if (bt.available()) c = bt.read();
  else if (Serial.available()) c = Serial.read();
  if (c == '\n' || c == '\r' || c == ' ') return -1;
  if (c >= 'a' && c <= 'z') c -= 32;           // maiusculo
  return c;
}

void enviarAjuda() {
  Print &s = saida();
  s.println(F("--- COMANDOS ---"));
  s.println(F("S: iniciar/reiniciar teste"));
  s.println(F("R: ranking   P: status"));
  s.println(F("T: teste de entradas/saidas"));
  s.println(F("Z: zerar jogo   ?: ajuda"));
}

void enviarStatus() {
  Print &s = saida();
  s.println(F("--- STATUS ---"));
  s.print(F("Nivel ")); s.print(gamifNivel()); s.print(F(": ")); s.println(gamifNomeNivel());
  s.print(F("XP total: ")); s.println(gamifXp());
  s.print(F("Meta: ")); s.print(gamifSequencia()); s.print(F("/")); s.print(META_SEQUENCIA);
  s.println(F(" ciclos ideais seguidos"));
}

void enviarRanking() {
  Print &s = saida();
  s.println(F("--- RANKING (melhores pontuacoes) ---"));
  for (uint8_t i = 0; i < TAM_RANKING; i++) {
    s.print(i + 1); s.print(F("o: ")); s.print(gamifRanking(i)); s.println(F(" pts"));
  }
}

void enviarRelatorio(const Medicao &m, const Resultado &r, const EventosGamificacao &ev,
                     uint8_t desvios) {
  Print &s = saida();
  s.println(F("=== RELATORIO DO CICLO ==="));
  s.print(F("Temperatura media: ")); s.print(m.temperatura, 1); s.print(F(" C  (")); s.print(r.pontosTemp); s.println(F(" pts)"));
  s.print(F("pH medio: "));          s.print(m.ph, 1);          s.print(F("  ("));   s.print(r.pontosPh);   s.println(F(" pts)"));
  s.print(F("Claridade media: "));   s.print(m.luz, 0);         s.print(F(" %  (")); s.print(r.pontosLuz);  s.println(F(" pts)"));
  s.print(F("Obstaculos desviados: ")); s.println(desvios);
  s.print(F("RESULTADO: ")); s.println(nomeClasse(r.classe));
  s.print(F("PONTOS DO CICLO: ")); s.print(r.pontos); s.println(F("/100"));
  s.print(F("Nivel ")); s.print(gamifNivel()); s.print(F(" - ")); s.print(gamifNomeNivel());
  s.print(F(" | XP ")); s.println(gamifXp());
  if (ev.subiuNivel)   s.println(F("** SUBIU DE NIVEL! **"));
  if (ev.metaCumprida) { s.print(F("** META CUMPRIDA: ")); s.print(META_SEQUENCIA); s.print(F(" ciclos ideais! +")); s.print(BONUS_META); s.println(F(" XP **")); }
  if (ev.posicaoRanking > 0) { s.print(F("** ENTROU NO RANKING: ")); s.print(ev.posicaoRanking); s.println(F("o lugar **")); }
  s.println(F("Envie S (ou aperte o botao) para novo teste."));
}
