// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 11 · CAIXA (DevKit V1): MÚSICA QUE VEM PELO FIO + EFEITOS 8 BITS POR CIMA
// Grave junto com o placa_s3_V/teste/t11_mistura_envia no AMP.
// É o teste 8 com os efeitos do teste 6 misturados na mesma saída, no protocolo único
// (design.md 17.3): a música não para quando um efeito toca.
//
// Como funciona:
//   - Guarda o som que chega numa memória de 32 KB (~0,7 s de som).
//   - Só começa a tocar com a memória pela metade, para aguentar atrasos do fio.
//   - Pede cada pedaço de 512 bytes com um "C", só quando tem espaço para ele.
//   - Se a memória esvaziar no meio da música, conta uma FALHA (é o picote).
//
// LIGAÇÃO:
//   CAIXA GPIO 16 (RX2) <--- AMP GPIO 39 (TX)
//   CAIXA GPIO 17 (TX2) ---> AMP GPIO 40 (RX)
//   CAIXA GND ------------- AMP GND
//   UDA1334A: BCLK 27 · WSEL 14 · DIN 13 · VIN 3V3 · GND
//   (volume do amplificador no MÍNIMO antes de começar)
//
// Monitor Serial da CAIXA (115200):  + / - volume da música   m moeda (teste local)   i situação
// LED RGB:
//   verde      tudo certo, sem música agora
//   azul ciano tocando
//   amarelo    o AMP pediu música, mas o som ainda não chegou (piscadinha no começo é normal)
//   vermelho   piscou: o som picotou · fixo: a CAIXA não conseguiu iniciar o som
//
// Arduino IDE: placa "ESP32 Dev Module" · Monitor Serial 115200
// ============================================================================

#include <ESP_I2S.h>
#include "freertos/stream_buffer.h"

#define UART_RX    16     // RX2: vem do TX (39) do AMP
#define UART_TX    17     // TX2: vai no RX (40) do AMP
#define UART_BAUD  921600 // tem que ser igual no AMP
#define I2S_BCLK   27
#define I2S_WSEL   14
#define I2S_DIN    13
#define LED_R      25   // LED RGB de ÂNODO comum: o comum vai no 3V3
#define LED_G      33
#define LED_B      32

// --- PROTOCOLO (igual nas duas placas) --------------------------------------
#define T_SOM     0x01
#define T_INICIO  0x02
#define T_FIM     0x03
#define T_VOLUME  0x04
#define T_PARAR   0x05
#define T_EFEITO  0x10    // número do efeito: 0 golpe, 1 crítico, 2 dano, 3 moeda, 4 altar
#define T_CREDITO 0x81    // CAIXA -> AMP: quantos pedaços ela pode receber
#define PEDACO    512

#define TAM_MEMORIA   32768   // memória de som (32 KB = ~0,74 s a 22 kHz mono)
#define MAX_PEDIDOS   16      // pedaços pedidos ao mesmo tempo (16 x 512 = 8 KB)

I2SClass i2s;
StreamBufferHandle_t memoria;

enum Estado : uint8_t { PARADO, ENCHENDO, TOCANDO, ACABANDO };
const char* NOMES[] = { "parado", "enchendo", "tocando", "acabando" };
volatile Estado estado = PARADO;
volatile bool limpar = false, trocarTaxa = false;
volatile uint32_t taxaPedida = 22050;
volatile int volumeMusica = 7, volumeEfeitos = 8;
volatile uint32_t taxaSom = 22050;           // a taxa da música manda; os efeitos seguem

// --------------------------------------------------------------- EFEITOS 8 BITS (do teste 6)
enum Onda : uint8_t { PULSO_12, PULSO_25, PULSO_50, TRIANGULO, RUIDO };
struct Voz { Onda onda = PULSO_25; uint32_t fase = 0, passo = 0; int16_t volume = 0; uint16_t lfsr = 0x7FFF; uint8_t ruidoContador = 0; };
Voz efeito;

uint32_t passoDaNota(int midi) {
  if (midi <= 0) return 0;
  float freq = 440.0f * powf(2.0f, (midi - 69) / 12.0f);
  return (uint32_t)(freq * 4294967296.0f / taxaSom);
}

int8_t amostraDa(Voz& v) {
  if (v.volume <= 0 || v.passo == 0) return 0;
  v.fase += v.passo;
  int s;
  switch (v.onda) {
    case PULSO_12:  s = (v.fase < 0x20000000u) ? 127 : -127; break;
    case PULSO_25:  s = (v.fase < 0x40000000u) ? 127 : -127; break;
    case PULSO_50:  s = (v.fase < 0x80000000u) ? 127 : -127; break;
    case TRIANGULO: { uint32_t f = v.fase >> 24; s = (f < 128) ? (f * 2 - 127) : (383 - f * 2); break; }
    case RUIDO: default:
      if ((v.fase >> 28) != v.ruidoContador) {
        v.ruidoContador = v.fase >> 28;
        uint16_t bit = ((v.lfsr >> 0) ^ (v.lfsr >> 1)) & 1;
        v.lfsr = (v.lfsr >> 1) | (bit << 14);
      }
      s = (v.lfsr & 1) ? 127 : -127;
  }
  return (int8_t)((s * v.volume) / 15);
}

struct PassoEfeito { int8_t nota; uint8_t frames; Onda onda; uint8_t volume; };
const PassoEfeito FX_GOLPE[]   = { {50, 2, RUIDO, 15}, {40, 4, RUIDO, 10}, {0, 0, RUIDO, 0} };
const PassoEfeito FX_CRITICO[] = { {84, 2, PULSO_12, 15}, {91, 2, PULSO_12, 15}, {96, 3, PULSO_12, 15}, {60, 6, RUIDO, 14}, {0, 0, RUIDO, 0} };
const PassoEfeito FX_DANO[]    = { {55, 3, PULSO_50, 15}, {49, 3, PULSO_50, 12}, {43, 6, PULSO_50, 9}, {0, 0, RUIDO, 0} };
const PassoEfeito FX_MOEDA[]   = { {83, 3, PULSO_25, 12}, {88, 8, PULSO_25, 12}, {0, 0, RUIDO, 0} };
const PassoEfeito FX_ALTAR[]   = { {72, 6, TRIANGULO, 15}, {76, 6, TRIANGULO, 15}, {79, 6, TRIANGULO, 15}, {84, 14, TRIANGULO, 15}, {0, 0, RUIDO, 0} };
const PassoEfeito* const EFEITOS[] = { FX_GOLPE, FX_CRITICO, FX_DANO, FX_MOEDA, FX_ALTAR };
const char* NOMES_EFEITO[] = { "golpe", "critico", "dano", "moeda", "altar" };

const PassoEfeito* volatile efeitoPedido = nullptr;
const PassoEfeito* efeitoAtual = nullptr;
int efeitoFrames = 0;

void avancarEfeito() {                       // 60 vezes por segundo
  if (!efeitoAtual) return;
  if (efeitoFrames == 0) {
    if (efeitoAtual->frames == 0) { efeitoAtual = nullptr; efeito.volume = 0; return; }
    efeito.onda = efeitoAtual->onda;
    efeito.passo = passoDaNota(efeitoAtual->nota);
    efeito.volume = efeitoAtual->volume;
  }
  if (++efeitoFrames >= efeitoAtual->frames) { efeitoFrames = 0; efeitoAtual++; }
}
volatile uint32_t falhas = 0;

uint32_t pedacosOk = 0, quadrosRuins = 0, transbordos = 0, pedidosPerdidos = 0;
int pedidosEmAberto = 0;
uint32_t ultimoPedacoMs = 0;

bool pronta = false;                            // memória e saída de som iniciadas

void led(bool r, bool g, bool b) { digitalWrite(LED_R, !r); digitalWrite(LED_G, !g); digitalWrite(LED_B, !b); }   // ânodo comum: LOW acende

// --------------------------------------------------------------- TAREFA DE ÁUDIO
void tarefaAudio(void*) {
  static int16_t mono[256];
  static int16_t estereo[512];
  uint32_t taxaAtual = 22050;
  while (true) {
    if (limpar) {                                   // joga fora o que sobrou da música anterior
      uint8_t lixo[256];
      while (xStreamBufferReceive(memoria, lixo, sizeof(lixo), 0) > 0) {}
      limpar = false;
    }
    if (trocarTaxa) {
      trocarTaxa = false;
      if (taxaPedida != taxaAtual) {
        i2s.end();
        i2s.setPins(I2S_BCLK, I2S_WSEL, I2S_DIN);
        i2s.begin(I2S_MODE_STD, taxaPedida, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
        taxaAtual = taxaPedida;
        taxaSom = taxaAtual;
      }
    }

    size_t guardado = xStreamBufferBytesAvailable(memoria);
    if (estado == ENCHENDO && guardado >= TAM_MEMORIA / 2) estado = TOCANDO;

    size_t n = 0;
    if (estado == TOCANDO || estado == ACABANDO) {
      if (guardado >= PEDACO || (estado == ACABANDO && guardado > 0)) {
        n = xStreamBufferReceive(memoria, mono, guardado < PEDACO ? guardado : PEDACO, 0);
      } else if (estado == TOCANDO) {
        falhas++;                                   // memória vazia no meio da música = picote
      } else {
        estado = PARADO;                            // acabou o que tinha guardado
      }
    }

    if (efeitoPedido) { efeitoAtual = efeitoPedido; efeitoPedido = nullptr; efeitoFrames = 0; }

    // MISTURA: música (16 bits) + efeito (8 bits, ampliado), cada um com seu volume
    int vm = volumeMusica, ve = volumeEfeitos;
    size_t amostras = n / 2;
    static int contadorFrame = 0;
    const int amostrasPorFrame = taxaAtual / 60;
    for (size_t i = 0; i < 256; i++) {
      if (++contadorFrame >= amostrasPorFrame) { contadorFrame = 0; avancarEfeito(); }
      int32_t musica = i < amostras ? (int32_t)mono[i] * vm / 10 : 0;
      int32_t fx = (int32_t)amostraDa(efeito) * 160 * ve / 10;   // 127 x 160 = ~20000 no máximo
      int32_t soma = musica + fx;
      if (soma > 32767) soma = 32767;
      if (soma < -32768) soma = -32768;
      estereo[i * 2] = (int16_t)soma;
      estereo[i * 2 + 1] = (int16_t)soma;
    }
    i2s.write((uint8_t*)estereo, sizeof(estereo));  // espera o I2S ter espaço: isso dá o ritmo
  }
}

// --------------------------------------------------------------- QUADROS DO FIO
enum Passo : uint8_t { P_A5, P_5A, P_TIPO, P_NUM, P_TAM1, P_TAM2, P_DADOS, P_SOMA };
Passo passo = P_A5;
uint8_t qTipo, qSoma;
uint16_t qTam, qPos;
uint8_t qDados[PEDACO + 8];

void quadroCompleto() {
  switch (qTipo) {
    case T_SOM: {
      if (pedidosEmAberto > 0) pedidosEmAberto--;
      ultimoPedacoMs = millis();
      if (estado == PARADO || limpar) break;        // chegou depois de parar: ignora
      size_t guardou = xStreamBufferSend(memoria, qDados, qTam, 0);
      if (guardou < qTam) transbordos++;
      pedacosOk++;
      break;
    }
    case T_INICIO: {
      uint32_t t = qDados[0] | (qDados[1] << 8) | (qDados[2] << 16) | ((uint32_t)qDados[3] << 24);
      if (t < 8000 || t > 48000) t = 22050;
      taxaPedida = t; trocarTaxa = true;
      limpar = true;
      pedidosEmAberto = 0;
      pedacosOk = quadrosRuins = transbordos = pedidosPerdidos = 0;
      falhas = 0;
      estado = ENCHENDO;
      ultimoPedacoMs = millis();
      Serial.printf("> Começou: %lu Hz mono\n", (unsigned long)t);
      break;
    }
    case T_FIM:
      if (estado == ENCHENDO || estado == TOCANDO) estado = ACABANDO;
      Serial.println("> O AMP terminou de enviar; tocando o que sobrou");
      break;
    case T_VOLUME:
      if (qTam >= 1 && qDados[0] <= 10) volumeMusica = qDados[0];
      if (qTam >= 2 && qDados[1] <= 10) volumeEfeitos = qDados[1];
      Serial.printf("> Volume: musica %d/10 · efeitos %d/10\n", volumeMusica, volumeEfeitos);
      break;
    case T_EFEITO:
      if (qTam >= 1 && qDados[0] < 5) {
        efeitoPedido = EFEITOS[qDados[0]];
        Serial.printf("> Efeito: %s\n", NOMES_EFEITO[qDados[0]]);
      }
      break;
    case T_PARAR:
      estado = PARADO; limpar = true; pedidosEmAberto = 0;
      Serial.println("> Parado pelo AMP");
      break;
  }
}

void lerFio() {
  while (Serial2.available()) {
    uint8_t b = Serial2.read();
    switch (passo) {
      case P_A5:   if (b == 0xA5) passo = P_5A; break;
      case P_5A:   passo = (b == 0x5A) ? P_TIPO : (b == 0xA5 ? P_5A : P_A5); break;
      case P_TIPO: qTipo = b; qSoma = b; passo = P_NUM; break;
      case P_NUM:  qSoma ^= b; passo = P_TAM1; break;
      case P_TAM1: qTam = b; qSoma ^= b; passo = P_TAM2; break;
      case P_TAM2:
        qTam |= (uint16_t)b << 8; qSoma ^= b; qPos = 0;
        if (qTam > sizeof(qDados)) { quadrosRuins++; passo = P_A5; }
        else passo = qTam ? P_DADOS : P_SOMA;
        break;
      case P_DADOS:
        qDados[qPos++] = b; qSoma ^= b;
        if (qPos >= qTam) passo = P_SOMA;
        break;
      case P_SOMA:
        if (b == qSoma) quadroCompleto();
        else {                                      // quadro estragado: provavelmente era som
          quadrosRuins++;
          if (pedidosEmAberto > 0) pedidosEmAberto--;
        }
        passo = P_A5;
        break;
    }
  }
}

// pede mais pedaços enquanto couberem na memória
void pedirPedacos() {
  if (!(estado == ENCHENDO || estado == TOCANDO) || limpar) return;
  size_t livre = xStreamBufferSpacesAvailable(memoria);
  uint8_t pedir = 0;
  while (pedidosEmAberto + pedir < MAX_PEDIDOS && livre >= (size_t)(pedidosEmAberto + pedir + 1) * PEDACO) pedir++;
  if (pedir) {                                       // um quadro CRÉDITO com todos os pedidos juntos
    uint8_t q[8] = { 0xA5, 0x5A, T_CREDITO, 0, 1, 0, pedir, 0 };
    q[7] = q[2] ^ q[3] ^ q[4] ^ q[5] ^ q[6];
    Serial2.write(q, sizeof(q));
    pedidosEmAberto += pedir;
  }
  // pedido perdido no caminho: depois de 500 ms sem nada, pede tudo de novo
  if (pedidosEmAberto > 0 && millis() - ultimoPedacoMs > 500) {
    pedidosPerdidos += pedidosEmAberto;
    pedidosEmAberto = 0;
    ultimoPedacoMs = millis();
  }
}

// ----------------------------------------------------------------------------
void situacao() {
  size_t guardado = xStreamBufferBytesAvailable(memoria);
  Serial.printf("> %s · memória %u%% · pedaços %lu · ruins %lu · FALHAS %lu · transbordos %lu · pedidos perdidos %lu\n",
                NOMES[estado], (unsigned)(guardado * 100 / TAM_MEMORIA), (unsigned long)pedacosOk,
                (unsigned long)quadrosRuins, (unsigned long)falhas, (unsigned long)transbordos,
                (unsigned long)pedidosPerdidos);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  led(0, 0, 0);
  Serial.println("\n===== TESTE 11 · CAIXA: MUSICA PELO FIO + EFEITOS =====");
  Serial.println("Volume do amplificador no MINIMO!");

  memoria = xStreamBufferCreate(TAM_MEMORIA, 1);
  if (!memoria) { Serial.println("ERRO: sem memória para o som"); led(1, 0, 0); return; }

  i2s.setPins(I2S_BCLK, I2S_WSEL, I2S_DIN);
  bool ok = i2s.begin(I2S_MODE_STD, 22050, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
  Serial.printf("UDA1334A (BCLK %d, WSEL %d, DIN %d): %s\n", I2S_BCLK, I2S_WSEL, I2S_DIN, ok ? "OK" : "FALHOU");
  if (!ok) { led(1, 0, 0); return; }

  Serial2.setRxBufferSize(8192);
  Serial2.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);
  Serial.printf("UART2: RX2 %d <- TX 39 do AMP | TX2 %d -> RX 40 do AMP | %d baud\n", UART_RX, UART_TX, UART_BAUD);

  xTaskCreatePinnedToCore(tarefaAudio, "audio", 4096, nullptr, 5, nullptr, 1);
  pronta = true;
  Serial.println("Esperando o AMP... (no AMP: 3 = musica, m = moeda por cima)");
}

void loop() {
  if (!pronta) return;                              // fica no vermelho fixo
  lerFio();
  pedirPedacos();

  static Estado antes = PARADO;
  static uint32_t falhasAntes = 0;
  if (estado != antes) {
    if (antes == ACABANDO && estado == PARADO) {
      Serial.printf("> Terminou. FALHAS: %lu %s\n", (unsigned long)falhas,
                    falhas ? "→ o som picotou (o fio não deu conta)" : "→ som sem picotes");
      situacao();
    }
    antes = estado;
  }
  static uint32_t vermelhoAte = 0;                  // segura o vermelho 200 ms para dar para ver
  if (falhas != falhasAntes) { falhasAntes = falhas; vermelhoAte = millis() + 200; }
  if ((int32_t)(vermelhoAte - millis()) > 0) led(1, 0, 0);
  else if (estado == ENCHENDO) led(1, 1, 0);
  else if (estado == TOCANDO || estado == ACABANDO) led(0, 1, 1);
  else led(0, 1, 0);

  // o AMP pediu música, mas o som não chega: quase sempre é o fio de volta
  static uint32_t enchendoDesde = 0;
  if (estado != ENCHENDO) enchendoDesde = millis();
  else if (millis() - enchendoDesde > 4000) {
    enchendoDesde = millis();
    Serial.println("> O AMP pediu musica, mas o som nao chega. Confira o fio CAIXA 17 -> AMP 40.");
  }

  static uint32_t ultimo = 0;
  if ((estado == TOCANDO || estado == ENCHENDO) && millis() - ultimo >= 2000) { ultimo = millis(); situacao(); }

  if (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case '+': if (volumeMusica < 10) volumeMusica++; Serial.printf("> Volume da musica: %d/10\n", volumeMusica); break;
      case '-': if (volumeMusica > 0) volumeMusica--;  Serial.printf("> Volume da musica: %d/10\n", volumeMusica); break;
      case 'm': efeitoPedido = FX_MOEDA; Serial.println("> Efeito local: moeda"); break;
      case 'i': situacao(); break;
      case '\n': case '\r': break;
      default: Serial.println("+ / - volume da musica   m moeda   i situação");
    }
  }
}
