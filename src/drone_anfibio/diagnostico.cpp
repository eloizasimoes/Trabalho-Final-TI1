#include "diagnostico.h"
#include "config.h"
#include "sensores.h"
#include "atuadores.h"
#include "bluetooth.h"

void testeEntradasSaidas() {
  Print &s = saida();
  s.println(F("=== TESTE DE ENTRADAS E SAIDAS ==="));

  sensoresReiniciarFiltros();
  s.print(F("Temperatura: ")); s.print(lerTemperaturaC(), 1); s.println(F(" C"));
  s.print(F("pH (simulado): ")); s.println(lerPh(), 1);
  s.print(F("Claridade: ")); s.print(lerLuzPercent(), 0); s.println(F(" %"));
  s.print(F("Distancia: ")); s.print(lerDistanciaCm(), 0); s.println(F(" cm"));
  s.print(F("Botao: ")); s.println(digitalRead(PIN_BOTAO) == LOW ? F("PRESSIONADO") : F("SOLTO"));

  s.println(F("LED vermelho")); ledCor(true, false, false);  delay(500);
  s.println(F("LED verde"));    ledCor(false, true, false);  delay(500);
  s.println(F("LED azul"));     ledCor(false, false, true);  delay(500);
  ledApagar();

  s.println(F("Buzzer"));       buzzerBip(1000, 200);

  s.println(F("Motor: frente")); motorFrente(VEL_CRUZEIRO); delay(600);
  s.println(F("Motor: re"));     motorRecuar(VEL_RECUO);    delay(600);
  motorParar();

  s.println(F("=== FIM DO TESTE ==="));
}
