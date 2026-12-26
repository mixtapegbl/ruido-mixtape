// ============================================================================
// RUÍDO · PEDAL — os dois LDR
//
//   LDR 1 · pino 7 · a luz do quarto    (o DHT11 vai para o 15)
//   LDR 2 · pino 3 · a sua mão
//
// LDR solto:   3V3 --- LDR ---+--- pino
//                             |
//                           10 k
//                             |
//                            GND
// Em plaquinha: VCC no 3V3, GND no GND, AO no pino (o DO não é usado).
//
// ENSINAR: ligue o PEDAL segurando MENU. Ele mede com luz, mede tampado e guarda.
//          Funciona solto ou em plaquinha, porque ele aprende para que lado o valor anda.
// APAGAR:  ligue segurando VOLTAR.
// Sem ensinar, nada disto liga: o DHT11 continua no 7 e o jogo roda igual.
// ============================================================================
#pragma once
#include <Preferences.h>
#include "animacoes.h"

#define PINO_LDR_QUARTO   7
#define PINO_LDR_MAO      3
#define PINO_DHT_ANTIGO   7      // enquanto não existe LDR 1
#define PINO_DHT_NOVO    15

// a diferença mínima entre claro e tampado, em 4095, para acreditar no sensor
#define DIFERENCA_MINIMA 250
// tampar vale por 4 s: quarto escuro não conta como mão
#define MAO_VALE_MS    4000

struct Ldr {
  uint8_t pino;
  uint16_t claro, escuro;
  bool ligado;
  float luz;                      // 0 = como tampado, 100 = como na hora de ensinar
};
Ldr ldrQuarto = { PINO_LDR_QUARTO, 0, 0, false, 100 };
Ldr ldrMao = { PINO_LDR_MAO, 0, 0, false, 100 };

bool quartoEscuro = false, maoTampando = false;
uint32_t tampouEm = 0;

uint16_t lerLdr(uint8_t pino) {
  uint32_t soma = 0;
  for (uint8_t i = 0; i < 8; i++) soma += analogRead(pino);
  return soma / 8;
}

float porcentagem(const Ldr& l, uint16_t lido) {
  float p = 100.0f * ((float)lido - l.escuro) / ((float)l.claro - l.escuro);
  return constrain(p, 0.0f, 100.0f);
}

void lerLuzGuardada() {
  Preferences p;
  p.begin("luz", true);
  ldrQuarto.claro = p.getUShort("q_claro", 0);
  ldrQuarto.escuro = p.getUShort("q_escuro", 0);
  ldrMao.claro = p.getUShort("m_claro", 0);
  ldrMao.escuro = p.getUShort("m_escuro", 0);
  p.end();
  for (Ldr* l : { &ldrQuarto, &ldrMao }) l->ligado = abs(l->claro - l->escuro) >= DIFERENCA_MINIMA;
  Serial.printf("[LUZ] LDR do quarto: %s · LDR da mao: %s\n", ldrQuarto.ligado ? "ligado" : "desligado", ldrMao.ligado ? "ligado" : "desligado");
}

// ------------------------------------------------------------------ ENSINAR
void telaParada(Lcd& lcd, const char* l1, const char* l2) {
  static Quadro q;
  q.limpa();
  q.escreve(0, 0, l1);
  q.escreve(1, 0, l2);
  lcd.mostrar(q);
  while (!lcd.livre()) lcd.cuidar();
}

// pino sem nada ligado segue o resistor interno para os dois lados
bool pinoSolto(uint8_t pino) {
  pinMode(pino, INPUT_PULLUP);
  delay(3);
  bool alto = digitalRead(pino);
  pinMode(pino, INPUT_PULLDOWN);
  delay(3);
  bool baixo = !digitalRead(pino);
  pinMode(pino, INPUT);
  return alto && baixo;
}

void contagem(Lcd& lcd, const char* titulo, const char* pedido, int segundos) {
  char l2[17];
  for (int s = segundos; s > 0; s--) {
    snprintf(l2, sizeof(l2), "%-14s %d", pedido, s);
    telaParada(lcd, titulo, l2);
    delay(1000);
  }
}

void ensinarLuz(Lcd& lcd) {
  Ldr* todos[] = { &ldrQuarto, &ldrMao };
  bool solto[2];
  contagem(lcd, "LUZ NORMAL", "Nao tampe nada", 4);
  for (uint8_t i = 0; i < 2; i++) {
    solto[i] = pinoSolto(todos[i]->pino);
    todos[i]->claro = lerLdr(todos[i]->pino);
  }
  contagem(lcd, "TAMPE OS DOIS", "e segure", 5);
  for (uint8_t i = 0; i < 2; i++) {
    todos[i]->escuro = lerLdr(todos[i]->pino);
    solto[i] = solto[i] && pinoSolto(todos[i]->pino);
    if (solto[i]) todos[i]->escuro = todos[i]->claro;            // nada ligado: não acredita
  }

  Preferences p;
  p.begin("luz", false);
  p.putUShort("q_claro", ldrQuarto.claro);
  p.putUShort("q_escuro", ldrQuarto.escuro);
  p.putUShort("m_claro", ldrMao.claro);
  p.putUShort("m_escuro", ldrMao.escuro);
  p.end();
  const char* NOME[] = { "do quarto", "da mao" };
  for (uint8_t i = 0; i < 2; i++)
    Serial.printf("[LUZ] LDR %s (pino %d): claro %d, tampado %d%s\n", NOME[i], todos[i]->pino, todos[i]->claro, todos[i]->escuro,
                  solto[i] ? " · parece sem nada ligado" : abs(todos[i]->claro - todos[i]->escuro) < DIFERENCA_MINIMA ? " · quase nao mudou" : " · OK");
  lerLuzGuardada();
  char l1[17], l2[17];
  snprintf(l1, sizeof(l1), "LDR1 quarto %s", ldrQuarto.ligado ? "OK" : "--");
  snprintf(l2, sizeof(l2), "LDR2 mao    %s", ldrMao.ligado ? "OK" : "--");
  telaParada(lcd, l1, l2);
  delay(3500);
}

void apagarLuz(Lcd& lcd) {
  Preferences p;
  p.begin("luz", false);
  p.clear();
  p.end();
  telaParada(lcd, "LDR DESLIGADOS", "MENU ao ligar");
  delay(2500);
}

// ------------------------------------------------------------------ NO JOGO
// lê a cada 25 ms; devolve true quando algo mudou e o AMP precisa saber na hora
bool cuidarDaLuz() {
  static uint32_t ultima = 0;
  static bool podeTampar = false;               // só vale de novo depois de destampar
  uint32_t agora = millis();
  if (agora - ultima < 25) return false;
  ultima = agora;
  bool mudou = false;

  if (ldrQuarto.ligado) {
    // bem devagar (uns 2 s): a sombra de alguém passando não apaga o quarto
    ldrQuarto.luz += (porcentagem(ldrQuarto, lerLdr(ldrQuarto.pino)) - ldrQuarto.luz) * 0.02f;
    bool escuro = quartoEscuro ? ldrQuarto.luz < 40 : ldrQuarto.luz < 25;
    if (escuro != quartoEscuro) { quartoEscuro = escuro; mudou = true; }
  }
  if (ldrMao.ligado) {
    ldrMao.luz += (porcentagem(ldrMao, lerLdr(ldrMao.pino)) - ldrMao.luz) * 0.5f;
    if (ldrMao.luz > 55) podeTampar = true;
    bool tampando = maoTampando ? ldrMao.luz < 55 && agora - tampouEm < MAO_VALE_MS : podeTampar && ldrMao.luz < 35;
    if (tampando != maoTampando) {
      maoTampando = tampando;
      mudou = true;
      if (tampando) { tampouEm = agora; podeTampar = false; }
    }
  }
  return mudou;
}
