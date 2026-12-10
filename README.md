# Drone Anfíbio da Penelope Charmosa

Monitoramento ecológico gamificado de água doce com Arduino Uno.
Projeto Integrador (P4) - TI I Programação 2026/2 - PUC Minas (ICEI, Ciência da Computação).

**ODS:** 6 (água potável e saneamento), 14 (vida na água), 15 (vida terrestre), 5 (igualdade de gênero) e 10 (redução das desigualdades).

## O que é
Um drone anfíbio de baixo custo que navega por ciclos de 10 s, desvia de obstáculos com ultrassônico e mede **temperatura**, **pH** (simulado por potenciômetro) e **claridade** (LDR) da água. Compara as médias com as faixas ideais para vida em água doce, sinaliza o resultado por LED RGB e buzzer e envia um relatório ao **celular por Bluetooth**. A experiência é **gamificada**: pontos, níveis, metas e ranking.

## Equipe
Eloiza Simões Fernandes, Lívia Eduarda Aquino, Maria Luiza de Menezes e Sarah Martins Pedrosa.

## Links
- Pitch (vídeo até 3 min): [PREENCHER: link]
- Demonstração (vídeo): [PREENCHER: link]
- Simulação no Tinkercad: https://www.tinkercad.com/things/cDZJ3SxA7iu-projeto-4-drone-anfibio?sharecode=G9sy6NmZdEry7OIyBZxjRh0ng9sHqU5_K2j_Fk7QjcA

## Estrutura do repositório
```
src/drone_anfibio/     código do Arduino (abrir drone_anfibio.ino na IDE)
docs/algoritmo.pdf     pseudocódigo e fluxograma
docs/relatorio.pdf     relatório completo
docs/apresentacao.pdf  slides
docs/proposta_mvp.pdf  proposta de produto (1 página)
docs/pitch_roteiro.md  roteiro do pitch de 3 minutos
docs/exemplo_saida_serial.txt  exemplo de saída (simulação no computador)
fotos/                 fotos do protótipo e esquemático exportado
videos/                vídeos (ou links no README)
```

## Como rodar
1. Instale a Arduino IDE e abra `src/drone_anfibio/drone_anfibio.ino` (a pasta precisa manter o nome `drone_anfibio`).
2. Placa: **Arduino Uno**. As bibliotecas `SoftwareSerial` e `EEPROM` já vêm com a IDE.
3. Compile, envie e abra o Monitor Serial a 9600 bps (ou pareie o celular com o módulo HC-05/HC-06).
4. Aperte o botão (D7) ou envie **S** para iniciar um teste de 10 s.

## Pinagem
| Pino | Ligação | Pino | Ligação |
|---|---|---|---|
| A0 | LDR | D5 | Motor (-) PWM |
| A1 | Potenciômetro (pH simulado) | D6 | Motor (+) PWM |
| A2 | TMP36 | D7 | Botão (INPUT_PULLUP) |
| A3 | Potenciômetro de calibração do LDR | D8 | LED verde |
| D2 | ECHO (HC-SR04) | D9 | LED azul (PWM) |
| D3 | TRIG (HC-SR04) | D10 | LED vermelho (PWM) |
| D4 | Buzzer | D11 / D12 | Bluetooth: RX do Arduino / TX do Arduino |

Cuidados: divisor de tensão (ex.: 1 kΩ + 2 kΩ) entre o TX do Arduino (D12) e o RX do HC-05; motor real com transistor ou ponte H.

## Comandos (celular ou Monitor Serial)
`S` iniciar/reiniciar teste - `R` ranking - `P` status - `T` teste de entradas/saídas - `Z` zerar jogo - `?` ajuda

## Requisitos do enunciado
| Requisito | Onde |
|---|---|
| Entrada física | Botão (D7) |
| 2 entradas analógicas | TMP36, pH (pot.), LDR |
| Entrada digital | HC-SR04 (eco) |
| Saída analógica (PWM) | Motor (D5/D6) e LED azul (D9) |
| 2 saídas digitais | LEDs verde e vermelho, buzzer |
| Gamificação (3+) | Pontos, níveis, metas, ranking (`gamificacao.cpp`) |
| ODS | 6, 14, 15, 5 e 10 |
| Celular (Bluetooth) | `bluetooth.cpp` |
| Filtragem e calibração | `filtro.cpp`, `calibracao.cpp`, `sensores.cpp` |
| Código modular | 8 módulos .h/.cpp + `config.h` |

## Gamificação
- **Pontos:** 0 a 100 por ciclo (temperatura 34, pH 33, claridade 33; faixa ideal = peso cheio, tolerável = metade).
- **Níveis:** Plâncton (0 XP), Girino (150), Peixe (350), Tartaruga (600), Guardião do Rio (900).
- **Metas:** 3 ciclos ideais seguidos = +50 XP.
- **Ranking:** top 3, salvo na EEPROM.

## Limitações
O pH é simulado e o LDR não mede turbidez de verdade; as faixas ideais (em `config.h`) são uma referência a validar com especialistas. O resultado é uma triagem, não substitui análise laboratorial.
