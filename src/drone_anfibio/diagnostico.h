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
