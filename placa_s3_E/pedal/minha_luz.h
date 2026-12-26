// ============================================================================
// RUÍDO · PEDAL — a média e o valor dos LDR
//
// ESTE ARQUIVO É DO GABRIEL.
// O jogo só usa o resultado das duas funções. Mexa dentro delas à vontade,
// só não mude o nome nem o que cada uma recebe.
// Para conferir: teste/t17_media_ldr
// ============================================================================
#pragma once
#include <Arduino.h>

// 1. MÉDIA
// Recebe o pino e devolve um número só, de 0 a 4095.
// Por enquanto lê uma vez só: funciona, mas o valor treme.
uint16_t mediaDoLdr(uint8_t pino) {
  return analogRead(pino);
}

// 2. VALOR
// Transforma a média em porcentagem: 0 = tampado, 100 = claro.
// "claro" e "escuro" são o que o PEDAL mediu quando você ensinou segurando MENU.
// Por enquanto só responde 0 ou 100: não sabe dizer "meio escuro".
// Cuidado: na plaquinha o escuro é MAIOR que o claro. A conta tem que servir para os dois.
float valorDaLuz(uint16_t media, uint16_t claro, uint16_t escuro) {
  if (abs(media - claro) < abs(media - escuro)) return 100;
  return 0;
}
