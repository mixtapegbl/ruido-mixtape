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
// O valor vale direto, de 0 a 4095 (minha_luz.h). Não precisa ensinar nada.
// LDR solto sobe com a luz e a plaquinha desce. Se a calibração do teste 17 está
// guardada na placa, ela diz qual é; sem ela, vale o LDR solto.
// ============================================================================
#pragma once
#include <Preferences.h>
#include "minha_luz.h"

#define PINO_LDR_QUARTO   7
#define PINO_LDR_MAO      3
#define PINO_DHT         15      // o 7 agora é do LDR 1

// tampar vale por 4 s: quarto escuro não conta como mão
#define MAO_VALE_MS     4000
// o quarto só muda depois de 2 s: a sombra de alguém passando não conta
#define QUARTO_ESPERA_MS 2000

struct Ldr {
  uint8_t pino;
  bool ligado;                    // false = pino sem nada
  bool aoContrario;               // plaquinha: o valor desce quando clareia
  int luz;                        // 0 = escuro, 4095 = o máximo
};
Ldr ldrQuarto = { PINO_LDR_QUARTO, false, false, LUZ_MAXIMA };
Ldr ldrMao = { PINO_LDR_MAO, false, false, LUZ_MAXIMA };

bool quartoEscuro = false, maoTampando = false;
uint32_t tampouEm = 0;

int luzAgora(const Ldr& l) {
  int v = constrain(valorDoLdr(l.pino), 0, LUZ_MAXIMA);
  return l.aoContrario ? LUZ_MAXIMA - v : v;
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

void iniciarLuz() {
  Preferences p;
  if (p.begin("pedal_cfg", true)) {         // guardado pelo teste 17
    ldrQuarto.aoContrario = p.getUShort("e_quarto", 0) > p.getUShort("c_quarto", 0) + 250;
    ldrMao.aoContrario = p.getUShort("e_mao", 0) > p.getUShort("c_mao", 0) + 250;
    p.end();
  }
  const char* NOME[] = { "1, quarto", "2, mao" };
  Ldr* todos[] = { &ldrQuarto, &ldrMao };
  for (uint8_t i = 0; i < 2; i++) {
    Ldr& l = *todos[i];
    l.ligado = !pinoSolto(l.pino);
    if (l.ligado) l.luz = luzAgora(l);
    Serial.printf("[LUZ] LDR %s (pino %d): %s%s\n", NOME[i], l.pino, l.ligado ? "ligado" : "sem nada no pino", l.aoContrario ? ", plaquinha" : "");
  }
}

// lê a cada 25 ms; devolve true quando algo mudou e o AMP precisa saber na hora
bool cuidarDaLuz() {
  static uint32_t ultima = 0, quartoIgualDesde = 0;
  static bool podeTampar = false;               // só vale de novo depois de destampar
  uint32_t agora = millis();
  if (agora - ultima < 25) return false;
  ultima = agora;
  bool mudou = false;

  if (ldrQuarto.ligado) {
    ldrQuarto.luz = luzAgora(ldrQuarto);
    bool querMudar = quartoEscuro ? ldrQuarto.luz > CLARO_ACIMA : ldrQuarto.luz < ESCURO_ABAIXO;
    if (!querMudar) quartoIgualDesde = agora;
    else if (agora - quartoIgualDesde >= QUARTO_ESPERA_MS) {
      quartoEscuro = !quartoEscuro;
      quartoIgualDesde = agora;
      mudou = true;
    }
  }
  if (ldrMao.ligado) {
    ldrMao.luz = luzAgora(ldrMao);
    if (ldrMao.luz > CLARO_ACIMA) podeTampar = true;
    bool tampando = maoTampando ? ldrMao.luz < CLARO_ACIMA && agora - tampouEm < MAO_VALE_MS : podeTampar && ldrMao.luz < ESCURO_ABAIXO;
    if (tampando != maoTampando) {
      maoTampando = tampando;
      mudou = true;
      if (tampando) { tampouEm = agora; podeTampar = false; }
    }
  }
  return mudou;
}
