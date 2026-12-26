// ============================================================================
// RUÍDO · PEDAL — o valor dos LDR
//
// Sem média e sem ensinar: o jogo usa a leitura direta do pino.
//   0 = escuro        4095 = o máximo de luz
//
// Os dois limites abaixo são os únicos números para mexer. O OLED mostra o valor
// de cada LDR o tempo todo: olhe ali antes de trocar.
// Contas com o LDR GL5528 da folha de dados (15 k em 10 lux) e resistor de 10 k.
// ============================================================================
#pragma once
#include <Arduino.h>

#define LUZ_MAXIMA     4095
#define ESCURO_ABAIXO   900      // uns 3 lux: luz apagada, ou a mão em cima
#define CLARO_ACIMA    1300      // uns 6 lux: acendeu de novo, ou destampou

int valorDoLdr(uint8_t pino) {
  return analogRead(pino);
}
