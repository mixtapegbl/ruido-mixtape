// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// Teste 17 · Placa E (PEDAL): confere a média e o valor dos LDR (minha_luz.h)
// Não precisa do AMP nem do rádio.
//
// Abra o Plotter Serial (115200) e veja três linhas: cru, media e valor.
// Quanto melhor a média, mais lisa fica a linha dela perto da crua.
//
// No Monitor Serial, mande uma letra:
//   1 = LDR do quarto (pino 7)     2 = LDR da mão (pino 3)
//   c = guardar o CLARO agora      e = guardar o ESCURO agora (tampe antes)
//   t = corrigir: confere a conta, o quanto treme e o tempo que leva
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI
// ============================================================================
#include "../../pedal/minha_luz.h"

uint8_t pino = 7;
uint16_t claro = 3400, escuro = 500;     // troque com as letras c e e
int erros = 0;

void confere(const char* nome, bool ok, const char* dica) {
  if (!ok) erros++;
  Serial.printf("%s %s%s%s\n", ok ? "ok  " : "ERRO", nome, ok ? "" : " -> ", ok ? "" : dica);
}

void confereConta(const char* nome, uint16_t media, uint16_t c, uint16_t e, float certo) {
  float v = valorDaLuz(media, c, e);
  char dica[48];
  snprintf(dica, sizeof(dica), "deu %.1f, o certo e %.0f", v, certo);
  confere(nome, fabsf(v - certo) <= 1.5f, dica);
}

// o maior menos o menor em 100 leituras seguidas: o quanto o valor treme
int tremor(bool comMedia) {
  int maior = 0, menor = 4095;
  for (int i = 0; i < 100; i++) {
    int v = comMedia ? mediaDoLdr(pino) : analogRead(pino);
    maior = max(maior, v);
    menor = min(menor, v);
    delay(2);
  }
  return maior - menor;
}

void corrigir() {
  erros = 0;
  char dica[64];
  Serial.println("\n----- CORRECAO -----");
  confereConta("claro vira 100", 3400, 3400, 500, 100);
  confereConta("tampado vira 0", 500, 3400, 500, 0);
  confereConta("no meio vira 50", 1950, 3400, 500, 50);
  confereConta("um quarto vira 25", 1225, 3400, 500, 25);
  confereConta("plaquinha: meio vira 50", 1950, 500, 3400, 50);
  confereConta("plaquinha: tampado vira 0", 3400, 500, 3400, 0);
  confereConta("mais claro que o claro para em 100", 4000, 3400, 500, 100);
  confereConta("mais escuro que o escuro para em 0", 100, 3400, 500, 0);

  uint32_t antes = micros();
  for (int i = 0; i < 20; i++) mediaDoLdr(pino);
  float leva = (micros() - antes) / 20000.0f;
  snprintf(dica, sizeof(dica), "leva %.2f ms, o limite e 2 ms", leva);
  confere("a media e rapida", leva <= 2.0f, dica);

  int cru = tremor(false), com = tremor(true);
  snprintf(dica, sizeof(dica), "cru treme %d, com a media %d: tem que cair pela metade", cru, com);
  confere("a media tira o tremor", com * 2 <= cru || com <= 6, dica);
  Serial.printf("tremor: cru %d, com a media %d · tempo da media: %.2f ms\n", cru, com, leva);
  Serial.printf(erros ? "----- %d para arrumar -----\n\n" : "----- TUDO CERTO! -----\n\n", erros);
  delay(4000);
}

void setup() {
  Serial.begin(115200);
  delay(1200);
  Serial.println("\n===== TESTE 17 · MEDIA DOS LDR =====");
  corrigir();
}

void loop() {
  if (Serial.available()) {
    char letra = Serial.read();
    if (letra == '1') pino = 7;
    else if (letra == '2') pino = 3;
    else if (letra == 'c') { claro = mediaDoLdr(pino); Serial.printf("claro = %d\n", claro); }
    else if (letra == 'e') { escuro = mediaDoLdr(pino); Serial.printf("escuro = %d\n", escuro); }
    else if (letra == 't') corrigir();
  }
  uint16_t cru = analogRead(pino);
  uint16_t media = mediaDoLdr(pino);
  // valor vezes 40, para as três linhas caberem no mesmo desenho
  Serial.printf("cru:%d,media:%d,valor:%d\n", cru, media, (int)(valorDaLuz(media, claro, escuro) * 40));
  delay(50);
}
