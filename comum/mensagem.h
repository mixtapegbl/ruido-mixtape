// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// comum/mensagem.h · o "idioma" do rádio entre o AMP (Placa V) e o PEDAL (Placa E)
//
// AMP e PEDAL incluem ESTE arquivo:  #include "../../comum/mensagem.h"
// Mudou algo aqui? Grave de novo nas DUAS placas, senão elas param de se entender
// (o receptor descarta mensagens com tamanho diferente).
// ============================================================================
#pragma once
#include <stdint.h>

// --- Endereços (MAC) confirmados nos testes ---------------------------------
static const uint8_t macPlacaV[6] = {0xA4, 0xCB, 0x8F, 0xD4, 0xAB, 0x34};   // AMP (console)
static const uint8_t macPlacaE[6] = {0xA4, 0xCB, 0x8F, 0xD3, 0x4F, 0x00};   // PEDAL (controle)

#define CANAL_RADIO 1   // até o Wi-Fi entrar (design.md, seção 11)

// --- Tipos de mensagem --------------------------------------------------------
enum TipoMsg : uint8_t {
  MSG_PING  = 1,   // as duas, a cada 1 s: mantém o LED de conexão verde
  MSG_BOTAO = 2,   // PEDAL -> AMP: botão, clique/segurou, giro do encoder
  MSG_LCD   = 3,   // AMP -> PEDAL: as duas linhas do LCD 16x2
  MSG_CLIMA = 4,   // PEDAL -> AMP: temperatura e umidade do DHT11
  MSG_BATALHA = 5, // AMP -> PEDAL: o que o OLED mostra durante a luta
  MSG_GOLPE = 6,   // PEDAL -> AMP: apertou OK na barra ou na defesa, com o tempo exato
  MSG_LUZ = 7,     // PEDAL -> AMP: os dois LDR
  MSG_PROVA = 8    // PEDAL -> AMP: como você está indo na prova, 16 vezes por segundo
};

enum Botao : uint8_t { B_MENU, B_CIMA, B_BAIXO, B_OK, B_VOLTAR, B_ENC_SW, B_ENC_GIRO };
enum Acao  : uint8_t { CLIQUE = 0, SEGUROU = 1 };

// --- A mensagem (igual nas duas placas) --------------------------------------
typedef struct __attribute__((packed)) {
  uint8_t  tipo;          // TipoMsg
  uint8_t  botao;         // Botao
  uint8_t  acao;          // Acao
  int8_t   giro;          // encoder: +1 / -1
  float    temperatura;
  float    umidade;
  char     linha1[17];    // LCD: 16 letras + fim de texto
  char     linha2[17];
  uint32_t contador;      // sobe a cada envio: mostra mensagens perdidas
} Mensagem;

// --- A luta usa a mesma mensagem, com outro sentido nos campos ----------------
// MSG_BATALHA: botao = cena do OLED · acao = intenção do inimigo
//              umidade = há quantos ms a cena começou · contador = número da cena
//              linha1 = título · linha2 = texto (na prova: os 10 bytes da Prova, do provas.h)
// MSG_PROVA:   umidade = número da cena · temperatura = onde você está · giro = medidor
//              linha1 = acertos, erros e passo
// MSG_GOLPE:   a prova acabou · temperatura = nota de 0 a 100 · umidade = número da cena
enum CenaOled : uint8_t { OLED_NORMAL, OLED_INTENCAO, OLED_PROVA, OLED_TEXTO };
enum Intencao : uint8_t { VAI_ATACAR, VAI_FORTE, VAI_GUARDAR, VAI_TRUQUE };

// --- A luz do quarto e a mão ---------------------------------------------------
// MSG_LUZ: giro = luz do quarto em % · acao = soma das marcas abaixo
enum MarcaLuz : uint8_t { LUZ_TEM_QUARTO = 1, LUZ_TEM_MAO = 2, LUZ_ESCURO = 4, LUZ_TAMPADO = 8 };

// --- O LCD também se anima -----------------------------------------------------
// MSG_LCD: linha1 e linha2 = o texto que fica no final (códigos 1 a 8 são ícones do lcd.h)
//          botao = animação (AnimLcd) · contador = número do acontecimento
//          umidade = há quantos ms ele aconteceu · giro = área · temperatura = Corrupção
//          acao = perigo nas salas vizinhas (metade de baixo) e valor (metade de cima)
// O PEDAL só começa a animação quando o número do acontecimento muda.
enum AnimLcd : uint8_t {
  LCD_NADA, LCD_TROCA, LCD_GARRA, LCD_CHEFE, LCD_GOLPE, LCD_CRITICO, LCD_APANHA, LCD_VITORIA, LCD_NIVEL,
  LCD_MORTE, LCD_REBOBINA, LCD_BAU, LCD_CHAVE, LCD_TRANCADA, LCD_ALTAR, LCD_FITA, LCD_FUGIU, LCD_FIM, LCD_LIGAR,
  LCD_QUANTAS
};
#define SEM_DESCANSO 15    // perigo 15: está em luta ou menu, o LCD não mostra o coração

// Onde está o cursor da barra: -1 é a ponta esquerda, 0 o centro, +1 a direita.
// As duas placas usam esta mesma conta, então mostram o mesmo lugar.
static inline float posicaoBarra(float ms, float ida) {
  float voltas = ms / ida;
  int quantas = (int)voltas;
  float resto = voltas - quantas;
  return (quantas & 1) ? 1 - 2 * resto : 2 * resto - 1;
}
#define BARRA_PASSADAS 4   // o cursor atravessa 4 vezes; depois o golpe sai fraco
