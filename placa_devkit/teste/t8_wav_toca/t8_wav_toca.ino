// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 8 · CAIXA (DevKit V1) RECEBE O WAV PELO FIO E TOCA NO UDA1334A
// Grave junto com o placa_s3_V/teste/t8_wav_envia no AMP.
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
// Monitor Serial da CAIXA (115200):  + / - volume   i situação   h ajuda
// LED RGB: azul enchendo a memória · verde tocando · vermelho quando falha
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
volatile int volume = 7;
volatile uint32_t falhas = 0;

uint32_t pedacosOk = 0, quadrosRuins = 0, transbordos = 0, pedidosPerdidos = 0;
int pedidosEmAberto = 0;
uint32_t ultimoPedacoMs = 0;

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

    int v = volume;
    size_t amostras = n / 2;
    for (size_t i = 0; i < 256; i++) {
      int16_t s = i < amostras ? (int16_t)((int32_t)mono[i] * v / 10) : 0;
      estereo[i * 2] = s;
      estereo[i * 2 + 1] = s;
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
      if (qTam >= 1 && qDados[0] <= 10) { volume = qDados[0]; Serial.printf("> Volume: %d/10\n", volume); }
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
  while (pedidosEmAberto < MAX_PEDIDOS && livre >= (size_t)(pedidosEmAberto + 1) * PEDACO) {
    Serial2.write('C');
    pedidosEmAberto++;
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
  Serial.println("\n===== TESTE 8 · CAIXA TOCA O WAV QUE VEM PELO FIO =====");
  Serial.println("Volume do amplificador no MINIMO!");

  memoria = xStreamBufferCreate(TAM_MEMORIA, 1);
  if (!memoria) { Serial.println("ERRO: sem memória para o som"); return; }

  i2s.setPins(I2S_BCLK, I2S_WSEL, I2S_DIN);
  bool ok = i2s.begin(I2S_MODE_STD, 22050, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
  Serial.printf("UDA1334A (BCLK %d, WSEL %d, DIN %d): %s\n", I2S_BCLK, I2S_WSEL, I2S_DIN, ok ? "OK" : "FALHOU");

  Serial2.setRxBufferSize(8192);
  Serial2.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);
  Serial.printf("UART2: RX2 %d <- TX 39 do AMP | TX2 %d -> RX 40 do AMP | %d baud\n", UART_RX, UART_TX, UART_BAUD);

  xTaskCreatePinnedToCore(tarefaAudio, "audio", 4096, nullptr, 5, nullptr, 1);
  Serial.println("Esperando o AMP... (no AMP, digite 1 ou 2)");
}

void loop() {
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
  else if (estado == ENCHENDO) led(0, 0, 1);
  else if (estado == TOCANDO || estado == ACABANDO) led(0, 1, 0);
  else led(0, 0, 0);

  static uint32_t ultimo = 0;
  if ((estado == TOCANDO || estado == ENCHENDO) && millis() - ultimo >= 2000) { ultimo = millis(); situacao(); }

  if (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case '+': if (volume < 10) volume++; Serial.printf("> Volume: %d/10\n", volume); break;
      case '-': if (volume > 0) volume--;  Serial.printf("> Volume: %d/10\n", volume); break;
      case 'i': situacao(); break;
      case '\n': case '\r': break;
      default: Serial.println("+ / - volume   i situação");
    }
  }
}
