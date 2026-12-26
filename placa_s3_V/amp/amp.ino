// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// AMP · Placa V (console) — o jogo roda aqui
// Ponto de partida: teste 4 (mapa de salas com névoa). Grave o PEDAL na Placa E.
//
// Controles (Placa E):
//   CIMA / BAIXO / girar o encoder -> escolhe a saída
//   OK / apertar o encoder         -> anda pela saída escolhida
//   MENU                           -> +10 de Corrupção (teste da barra)
//   VOLTAR (segurar 2 s)           -> recomeça o mapa
//
// Sem o PEDAL dá para jogar pelo Monitor Serial (115200), uma letra por vez:
//   w = CIMA   s = BAIXO   e = OK   m = MENU   r = recomeça   i = informações
// A última linha da tela 2.0" mostra se o PEDAL está chegando e qual foi o último botão.
//
// Música: lê /som/fabrica.wav (explorando) e /som/chefe.wav (sala do chefe) do SD e manda
// pelo fio para a CAIXA, que precisa estar com o t11_mistura_toca gravado.
//   AMP 39 (TX) -> CAIXA 16 (RX2)   ·   AMP 40 (RX) <- CAIXA 17 (TX2)   ·   GND com GND
//   Monitor Serial:  + / - = volume da música
//
// Mapa: lê /mapas/area1.json do SD. Sem SD, usa o mapa embutido abaixo.
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI
// Biblioteca: ArduinoJson (Benoit Blanchon), versão 7
// ============================================================================

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <SPI.h>
#include <SD.h>
SPIClass spiSD(HSPI);        // barramento SPI só do cartão SD
#include <ArduinoJson.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// --- MATRIZ DE PINOS DA PLACA V ---------------------------------------------
#define PINO_SCL   18   // tela 2.0": SPI2 só dela
#define PINO_SDA   17
#define T09_SCL    12   // tela 0.96": SPI3 só dela
#define T09_SDA    11
#define T20_CS     10
#define T20_DC      9
#define T20_RST     8
// GPIO 7 livre: a tela 2.0" nao tem pino BLK (brilho fixo; fade por software)
#define T09_CS      6
#define T09_DC      5
#define T09_RST     4
#define SD_SCK     15   // SD: fios só dele, controlador SPI3 dividido com a 0.96"
#define SD_MOSI    16
#define SD_MISO    13
#define SD_CS      14
#define T09_BLK    48   // luz da 0.96" (PWM). É o mesmo pino do LED da placa: o LED não é mais usado
#define BOTAO_TOQUE 42  // TTP223: um toque religa as duas telas (teste 13)
#define UART_TX    39   // fio para o RX2 (16) da CAIXA
#define UART_RX    40   // fio que vem do TX2 (17) da CAIXA
#define UART_BAUD  921600
#define SPI_FREQ_TELAS 16000000   // 2.0": 16 MHz (a 27 MHz deu ruído; regra do t10)

#include "../../comum/mensagem.h"   // Mensagem, MACs e canal do rádio

// --- MAPA EMBUTIDO (igual ao /mapas/area1.json) -----------------------------
const char MAPA_PADRAO[] PROGMEM = R"json(
{
  "area": 1,
  "nome": "Fabrica",
  "inicio": 0,
  "salas": [
    { "id": 0, "x": 2, "y": 4, "tipo": "inicio",  "nome": "Linha de montagem", "texto": "Esteira parada",   "saidas": { "n": 1 } },
    { "id": 1, "x": 2, "y": 3, "tipo": "vazio",   "nome": "Corredor de graxa", "texto": "Cheiro de oleo",   "saidas": { "s": 0, "o": 2, "l": 3, "n": 5 } },
    { "id": 2, "x": 1, "y": 3, "tipo": "inimigo", "nome": "Deposito",          "texto": "Rato-Fio a vista", "saidas": { "l": 1, "n": 4 } },
    { "id": 3, "x": 3, "y": 3, "tipo": "bau",     "nome": "Almoxarifado",      "texto": "Um bau velho",     "saidas": { "o": 1 } },
    { "id": 4, "x": 1, "y": 2, "tipo": "altar",   "nome": "Capela do turno",   "texto": "Altar de sucata",  "saidas": { "s": 2, "n": 6 } },
    { "id": 5, "x": 2, "y": 2, "tipo": "porta",   "nome": "Portao de carga",   "texto": "Portao aberto",    "saidas": { "s": 1, "n": 7 }, "tranca": true },
    { "id": 6, "x": 1, "y": 1, "tipo": "chave",   "nome": "Vestiario",         "texto": "Armario aberto",   "saidas": { "s": 4 } },
    { "id": 7, "x": 2, "y": 1, "tipo": "vazio",   "nome": "Esteira norte",     "texto": "Vozes ao norte..", "saidas": { "s": 5, "n": 8, "l": 9 } },
    { "id": 8, "x": 2, "y": 0, "tipo": "chefe",   "nome": "Sala da Esteira",   "texto": "ESTEIRA-MAE!",     "saidas": { "s": 7 } },
    { "id": 9, "x": 3, "y": 1, "tipo": "inimigo", "nome": "Prensas",           "texto": "Prensa Viva!",     "saidas": { "o": 7 } }
  ]
}
)json";

// --- TELA 2.0" ST7789 (240x320) ---------------------------------------------
class TelaGrande : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  TelaGrande() {
    { auto c = _bus.config();
      c.spi_host   = SPI2_HOST;
      c.spi_mode   = 0;
      c.freq_write = SPI_FREQ_TELAS;
      c.freq_read  = 16000000;
      c.spi_3wire  = false;
      c.use_lock   = true;
      c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = PINO_SCL;
      c.pin_mosi = PINO_SDA;
      c.pin_miso = -1;
      c.pin_dc   = T20_DC;
      _bus.config(c);
      _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs   = T20_CS;
      c.pin_rst  = T20_RST;
      c.pin_busy = -1;
      c.panel_width  = 240;
      c.panel_height = 320;
      c.offset_x = 0;
      c.offset_y = 0;
      c.readable   = false;
      c.invert     = true;    // IPS: se as cores saírem invertidas, troque para false
      c.rgb_order  = false;   // se vermelho e azul trocarem, troque para true
      c.bus_shared = false;   // SPI2 só da tela 2.0"
      _panel.config(c); }
    setPanel(&_panel);
  }
};

// --- TELA 0.96" ST7735S (80x160) --------------------------------------------
class TelaPequena : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel;
  lgfx::Bus_SPI       _bus;
  lgfx::Light_PWM     _luz;
public:
  TelaPequena() {
    { auto c = _bus.config();
      c.spi_host   = SPI3_HOST;
      c.spi_mode   = 0;
      c.freq_write = 16000000;   // 0.96": calibrada a 16 MHz
      c.freq_read  = 16000000;
      c.spi_3wire  = false;
      c.use_lock   = true;
      c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = T09_SCL;
      c.pin_mosi = T09_SDA;
      c.pin_miso = -1;
      c.pin_dc   = T09_DC;
      _bus.config(c);
      _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs   = T09_CS;
      c.pin_rst  = T09_RST;
      c.pin_busy = -1;
      c.panel_width   = 80;
      c.panel_height  = 160;
      c.memory_width  = 132;
      c.memory_height = 162;
      c.offset_x = 24;        // calibrado em 21/12 (teste 13, rotação 3)
      c.offset_y = 2;
      c.readable   = false;
      c.invert     = false;
      c.rgb_order  = true;
      c.bus_shared = true;    // fios só dela (12/11), mas o controlador SPI3 é dividido com o SD
      _panel.config(c); }
    { auto c = _luz.config();
      c.pin_bl = T09_BLK;
      c.invert = false;
      c.freq = 12000;
      c.pwm_channel = 7;
      _luz.config(c);
      _panel.setLight(&_luz); }
    setPanel(&_panel);
  }
};

TelaGrande  grande;
TelaPequena pequena;
LGFX_Sprite quadro(&grande);

// --- CORES (RGB565) -------------------------------------------------------------
#define COR_LARANJA   0xFC60   // MIXTAPE #FF9800
#define COR_NEVOA     0x2965   // sala vista mas não visitada
#define COR_CORREDOR  0x52AA
#define COR_FUNDO     0x0841

// --- ESTRUTURA DO MAPA ---------------------------------------------------------
#define MAX_SALAS 32
enum Dir : uint8_t { D_OESTE, D_NORTE, D_LESTE, D_SUL };   // ordem das saídas no LCD
const char SIMBOLO[4] = { '<', '^', '>', 'v' };
const char* CHAVE_DIR[4] = { "o", "n", "l", "s" };

struct Sala {
  int8_t x, y;
  char tipo[10];
  char nome[24];
  char texto[17];
  int8_t saida[4];           // id da sala vizinha ou -1
  bool tranca;
  bool visitada;
  bool resolvida;            // baú aberto, chave pega, etc.
};
Sala salas[MAX_SALAS];
uint8_t qtdSalas = 0;
char nomeArea[24] = "";
int8_t salaAtual = 0, salaInicio = 0;
uint8_t saidaEscolhida = 0;  // índice dentro da lista de saídas existentes

// --- JOGADOR (valores de teste) -------------------------------------------------
int vida = 40, vidaMax = 40, mana = 10, manaMax = 10, corrupcao = 0, sucata = 0;
bool temChave = false;
char evento[17] = "";        // linha 2 do LCD

bool sdOk = false;
bool mapaDoSd = false;

// --- RÁDIO ---------------------------------------------------------------------
#define TAM_FILA 16
Mensagem fila[TAM_FILA];
volatile uint8_t filaIni = 0, filaFim = 0;
portMUX_TYPE trava = portMUX_INITIALIZER_UNLOCKED;
volatile uint32_t ultimoContatoE = 0;
bool pedalConectado = false;
volatile int8_t sinalDbm = 0;            // força do sinal do PEDAL (perto de -40 é forte, -80 é fraco)
uint32_t botoesRecebidos = 0;            // quantos botões já chegaram pelo rádio
char ultimoBotao[10] = "nenhum";
const char* NOME_BOTAO[] = { "MENU", "CIMA", "BAIXO", "OK", "VOLTAR", "GIRO OK", "GIRO" };

// alguém falou com o AMP, mas não é o PEDAL cadastrado (ou a mensagem é de outra versão)
volatile bool chegouEstranho = false;
uint8_t macEstranho[6];
volatile int tamEstranho = 0;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void aoEnviar(const esp_now_send_info_t* info, esp_now_send_status_t status) {}
#else
void aoEnviar(const uint8_t* mac, esp_now_send_status_t status) {}
#endif

void aoReceber(const esp_now_recv_info_t* info, const uint8_t* dados, int tam) {
  if (tam != sizeof(Mensagem) || memcmp(info->src_addr, macPlacaE, 6) != 0) {
    memcpy(macEstranho, info->src_addr, 6);
    tamEstranho = tam;
    chegouEstranho = true;
    return;
  }
  ultimoContatoE = millis();
  sinalDbm = info->rx_ctrl->rssi;
  portENTER_CRITICAL(&trava);
  uint8_t prox = (filaFim + 1) % TAM_FILA;
  if (prox != filaIni) { memcpy(&fila[filaFim], dados, sizeof(Mensagem)); filaFim = prox; }
  portEXIT_CRITICAL(&trava);
}

bool pegarDaFila(Mensagem& m) {
  bool tem = false;
  portENTER_CRITICAL(&trava);
  if (filaIni != filaFim) { memcpy(&m, &fila[filaIni], sizeof(Mensagem)); filaIni = (filaIni + 1) % TAM_FILA; tem = true; }
  portEXIT_CRITICAL(&trava);
  return tem;
}

void enviarParaE(uint8_t tipo, const char* l1 = "", const char* l2 = "") {
  Mensagem m = {};
  m.tipo = tipo;
  strncpy(m.linha1, l1, 16);
  strncpy(m.linha2, l2, 16);
  esp_now_send(macPlacaE, (uint8_t*)&m, sizeof(Mensagem));
}

bool iniciarRadio() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  WiFi.setSleep(false);                  // rádio sempre acordado: não perde mensagem cochilando
  esp_wifi_set_channel(CANAL_RADIO, WIFI_SECOND_CHAN_NONE);
  if (esp_now_init() != ESP_OK) return false;
  esp_now_register_send_cb(aoEnviar);
  esp_now_register_recv_cb(aoReceber);
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, macPlacaE, 6);
  peer.channel = CANAL_RADIO;
  peer.encrypt = false;
  return esp_now_add_peer(&peer) == ESP_OK;
}

// --- CARREGAR O MAPA -----------------------------------------------------------
bool lerMapa(JsonDocument& doc) {
  // limpa todas as posições antes: os ids do site pulam números (id = y*5 + x)
  // e as posições vazias não podem guardar restos do mapa anterior
  memset(salas, 0, sizeof(salas));
  for (Sala& s : salas) for (int d = 0; d < 4; d++) s.saida[d] = -1;
  qtdSalas = 0;
  strlcpy(nomeArea, doc["nome"] | "Area", sizeof(nomeArea));
  salaInicio = doc["inicio"] | 0;
  for (JsonObject s : doc["salas"].as<JsonArray>()) {
    int id = s["id"] | -1;
    if (id < 0 || id >= MAX_SALAS) continue;
    Sala& sala = salas[id];
    sala.x = s["x"] | 0;
    sala.y = s["y"] | 0;
    strlcpy(sala.tipo,  s["tipo"]  | "vazio", sizeof(sala.tipo));
    strlcpy(sala.nome,  s["nome"]  | "",      sizeof(sala.nome));
    strlcpy(sala.texto, s["texto"] | "",      sizeof(sala.texto));
    for (int d = 0; d < 4; d++) sala.saida[d] = s["saidas"][CHAVE_DIR[d]] | -1;
    sala.tranca = s["tranca"] | false;
    sala.visitada = false;
    sala.resolvida = false;
    if (id + 1 > qtdSalas) qtdSalas = id + 1;
  }
  return qtdSalas > 0;
}

void carregarMapa() {
  JsonDocument doc;
  mapaDoSd = false;
  if (sdOk && SD.exists("/mapas/area1.json")) {
    File f = SD.open("/mapas/area1.json");
    DeserializationError erro = deserializeJson(doc, f);
    f.close();
    if (!erro && lerMapa(doc)) { mapaDoSd = true; Serial.println("[MAPA] /mapas/area1.json do SD"); return; }
    Serial.printf("[MAPA] Erro no JSON do SD: %s -> usando o mapa embutido\n", erro.c_str());
  }
  deserializeJson(doc, MAPA_PADRAO);
  lerMapa(doc);
  Serial.println("[MAPA] Mapa embutido");
}

// --- SOM: MÚSICA DO SD E EFEITOS PELO FIO DA CAIXA (protocolo do teste 11) ------
// quadro: A5 5A | tipo | número | tamanho (2 bytes) | dados | verificação (XOR)
#define T_SOM     0x01
#define T_INICIO  0x02
#define T_VOLUME  0x04
#define T_EFEITO  0x10
#define T_CREDITO 0x81
enum Efeito : uint8_t { FX_GOLPE, FX_CRITICO, FX_DANO, FX_MOEDA, FX_ALTAR };

File wav;
const char* musicaAtual = "";
bool tocando = false;
uint32_t wavInicio = 0, wavTamanho = 0, wavRestante = 0, wavTaxa = 0;
uint16_t wavCanais = 0;
uint8_t juntar = 1;                      // 2 = junta 2 amostras em 1 (44,1 kHz vira 22 kHz)
int creditos = 0;                        // pedaços que a CAIXA pediu
uint8_t numeroQuadro = 0;
int volumeMusica = 7, volumeEfeitos = 8;
uint32_t ultimoCredito = 0;
bool caixaConectada = false;

void enviarQuadro(uint8_t tipo, const uint8_t* dados, uint16_t n) {
  uint8_t cab[6] = { 0xA5, 0x5A, tipo, numeroQuadro++, (uint8_t)(n & 0xFF), (uint8_t)(n >> 8) };
  uint8_t soma = cab[2] ^ cab[3] ^ cab[4] ^ cab[5];
  for (uint16_t i = 0; i < n; i++) soma ^= dados[i];
  Serial1.write(cab, 6);
  if (n) Serial1.write(dados, n);
  Serial1.write(soma);
}

void tocarEfeito(uint8_t n) {
  enviarQuadro(T_EFEITO, &n, 1);
}

void enviarVolume() {
  uint8_t v[2] = { (uint8_t)volumeMusica, (uint8_t)volumeEfeitos };
  enviarQuadro(T_VOLUME, v, 2);
}

// avisa a CAIXA que vai começar uma música (também serve para acordar a CAIXA que ligou depois)
void avisarInicio() {
  uint32_t taxa = wavTaxa / juntar;
  uint8_t t[4] = { (uint8_t)taxa, (uint8_t)(taxa >> 8), (uint8_t)(taxa >> 16), (uint8_t)(taxa >> 24) };
  creditos = 0;
  enviarQuadro(T_INICIO, t, 4);
  enviarVolume();
  ultimoCredito = millis();
}

uint32_t ler32(File& f) {
  uint8_t b[4] = {0};
  f.read(b, 4);
  return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24);
}

uint16_t ler16(File& f) {
  uint8_t b[2] = {0};
  f.read(b, 2);
  return b[0] | (b[1] << 8);
}

// abre o WAV e deixa no começo do som; devolve false se o arquivo não servir
bool abrirWav(const char* caminho) {
  if (wav) wav.close();
  wav = SD.open(caminho, FILE_READ);
  if (!wav) return false;

  char id[5] = {0}, tipo[5] = {0};
  wav.read((uint8_t*)id, 4);
  ler32(wav);
  wav.read((uint8_t*)tipo, 4);
  if (strcmp(id, "RIFF") || strcmp(tipo, "WAVE")) return false;

  uint16_t formato = 0, bits = 0;
  while (wav.available()) {
    char bloco[5] = {0};
    wav.read((uint8_t*)bloco, 4);
    uint32_t tam = ler32(wav);
    if (!strcmp(bloco, "fmt ")) {
      formato = ler16(wav);
      wavCanais = ler16(wav);
      wavTaxa = ler32(wav);
      ler32(wav);
      ler16(wav);
      bits = ler16(wav);
      if (tam > 16) wav.seek(wav.position() + (tam - 16));
    } else if (!strcmp(bloco, "data")) {
      if (formato != 1 || bits != 16 || wavCanais < 1 || wavCanais > 2 || tam == 0) return false;
      juntar = wavTaxa > 32000 ? 2 : 1;
      wavInicio = wav.position();
      wavTamanho = tam - tam % (wavCanais * 2 * juntar);
      wavRestante = wavTamanho;
      return true;
    } else {
      wav.seek(wav.position() + tam + (tam & 1));
    }
  }
  return false;
}

void tocarMusica(const char* caminho) {
  if (!strcmp(musicaAtual, caminho)) return;       // já é essa: não recomeça a cada sala
  musicaAtual = caminho;
  tocando = sdOk && abrirWav(caminho);
  Serial.printf("[SOM] %s: %s\n", caminho, tocando ? "OK" : "nao abriu (confira o cartao)");
  if (tocando) avisarInicio();
}

// lê do SD e manda 256 amostras; no fim do arquivo volta ao começo (a trilha é um loop)
void enviarPedaco() {
  static int16_t entrada[256 * 2 * 2];
  static int16_t saida[256];
  if (wavRestante == 0) {
    wav.seek(wavInicio);
    wavRestante = wavTamanho;
  }
  uint32_t passo = wavCanais * 2 * juntar;         // bytes do arquivo para cada amostra enviada
  uint32_t pedir = 256UL * passo;
  if (pedir > wavRestante) pedir = wavRestante;
  size_t lidos = wav.read((uint8_t*)entrada, pedir);
  lidos -= lidos % passo;
  if (lidos == 0) {
    Serial.println("[SOM] O cartao parou de ler: musica desligada");
    tocando = false;
    wav.close();
    return;
  }
  wavRestante -= lidos;

  uint32_t n = lidos / passo;
  uint8_t porAmostra = juntar * wavCanais;
  for (uint32_t i = 0; i < n; i++) {
    int32_t soma = 0;
    for (uint8_t k = 0; k < porAmostra; k++) soma += entrada[i * porAmostra + k];
    saida[i] = (int16_t)(soma / porAmostra);
  }
  enviarQuadro(T_SOM, (uint8_t*)saida, n * 2);
}

// lê os pedidos (CRÉDITO) que vêm da CAIXA
void lerCaixa() {
  static uint8_t passo = 0, tipo = 0, soma = 0, dado = 0;
  static uint16_t tam = 0, pos = 0;
  while (Serial1.available()) {
    uint8_t b = Serial1.read();
    switch (passo) {
      case 0: if (b == 0xA5) passo = 1; break;
      case 1: passo = (b == 0x5A) ? 2 : (b == 0xA5 ? 1 : 0); break;
      case 2: tipo = b; soma = b; passo = 3; break;
      case 3: soma ^= b; passo = 4; break;
      case 4: tam = b; soma ^= b; passo = 5; break;
      case 5:
        tam |= (uint16_t)b << 8; soma ^= b; pos = 0; dado = 0;
        passo = tam ? (tam <= 16 ? 6 : 0) : 7;
        break;
      case 6: if (pos == 0) dado = b; soma ^= b; if (++pos >= tam) passo = 7; break;
      case 7:
        if (b == soma && tipo == T_CREDITO) {
          creditos = min(creditos + dado, 32);
          ultimoCredito = millis();
          caixaConectada = true;
        }
        passo = 0;
        break;
    }
  }
}

// chamada em toda volta do loop(): mantém a música andando
void cuidarDoSom() {
  lerCaixa();
  for (uint8_t i = 0; i < 8 && tocando && creditos > 0; i++) {
    creditos--;
    enviarPedaco();
  }
  // 2 s sem a CAIXA pedir nada: ela ligou depois ou reiniciou. Avisa de novo.
  if (tocando && millis() - ultimoCredito > 2000) {
    caixaConectada = false;
    avisarInicio();
  }
}

// --- LÓGICA --------------------------------------------------------------------
uint8_t listarSaidas(uint8_t dirs[4]) {
  uint8_t n = 0;
  for (uint8_t d = 0; d < 4; d++) if (salas[salaAtual].saida[d] >= 0) dirs[n++] = d;
  return n;
}

bool salaVista(uint8_t id) {           // visitada ou vizinha de uma visitada
  if (salas[id].visitada) return true;
  for (uint8_t i = 0; i < qtdSalas; i++)
    if (salas[i].visitada)
      for (uint8_t d = 0; d < 4; d++) if (salas[i].saida[d] == id) return true;
  return false;
}

void entrarNaSala(int8_t id) {
  Sala& s = salas[id];
  bool primeira = !s.visitada;
  salaAtual = id;
  s.visitada = true;
  saidaEscolhida = 0;
  strlcpy(evento, s.texto, sizeof(evento));

  if (!strcmp(s.tipo, "bau") && !s.resolvida) { s.resolvida = true; sucata += 10; strlcpy(evento, "Bau: +10 Sucata", sizeof(evento)); tocarEfeito(FX_MOEDA); }
  else if (!strcmp(s.tipo, "chave") && !s.resolvida) { s.resolvida = true; temChave = true; strlcpy(evento, "Pegou a chave!", sizeof(evento)); tocarEfeito(FX_MOEDA); }
  else if (!strcmp(s.tipo, "altar")) { vida = vidaMax; mana = manaMax; strlcpy(evento, "Vida/mana cheias", sizeof(evento)); tocarEfeito(FX_ALTAR); }
  else if (!strcmp(s.tipo, "porta") && primeira) { strlcpy(evento, "Chave usada!", sizeof(evento)); tocarEfeito(FX_CRITICO); }
  else if (!strcmp(s.tipo, "inimigo") && !s.resolvida) { /* batalha: etapa 5 */ }

  tocarMusica(!strcmp(s.tipo, "chefe") ? "/som/chefe.wav" : "/som/fabrica.wav");
  Serial.printf("[SALA %d] %s | %s\n", id, s.nome, evento);
}

void tentarAndar() {
  uint8_t dirs[4];
  uint8_t n = listarSaidas(dirs);
  if (!n) return;
  int8_t destino = salas[salaAtual].saida[dirs[saidaEscolhida % n]];
  Sala& d = salas[destino];
  if (d.tranca && !d.visitada && !temChave) { strlcpy(evento, "Porta trancada!", sizeof(evento)); tocarEfeito(FX_DANO); return; }
  entrarNaSala(destino);
}

void recomecar() {
  for (uint8_t i = 0; i < qtdSalas; i++) { salas[i].visitada = false; salas[i].resolvida = false; }
  vida = vidaMax; mana = manaMax; corrupcao = 0; sucata = 0; temChave = false;
  entrarNaSala(salaInicio);
}

// --- TEXTO DO LCD -----------------------------------------------------------------
void montarLcd(char* l1, char* l2) {
  uint8_t dirs[4];
  uint8_t n = listarSaidas(dirs);
  char* p = l1;
  for (uint8_t i = 0; i < n; i++) {
    bool sel = (i == saidaEscolhida % n);
    *p++ = sel ? '[' : ' ';
    *p++ = SIMBOLO[dirs[i]];
    *p++ = sel ? ']' : ' ';
  }
  *p = 0;
  strlcpy(l2, evento, 17);
}

void enviarLcd() {
  char l1[17], l2[17];
  montarLcd(l1, l2);
  enviarParaE(MSG_LCD, l1, l2);
}

// --- DESENHO: TELA GRANDE (MAPA) ---------------------------------------------------
uint16_t corDoTipo(const Sala& s) {
  if (!strcmp(s.tipo, "inicio"))  return TFT_LIGHTGREY;
  if (!strcmp(s.tipo, "inimigo")) return 0xB104;          // vermelho ferrugem
  if (!strcmp(s.tipo, "bau"))     return s.resolvida ? 0x6B4D : 0xDDA0;
  if (!strcmp(s.tipo, "altar"))   return 0x2D7A;          // verde-água
  if (!strcmp(s.tipo, "chave"))   return s.resolvida ? 0x6B4D : TFT_YELLOW;
  if (!strcmp(s.tipo, "porta"))   return 0x9A60;          // marrom
  if (!strcmp(s.tipo, "chefe"))   return 0x780F;          // roxo
  return 0x4A69;                                          // vazio
}

int px(int8_t x) { return 24 + x * 48; }
int py(int8_t y) { return 24 + y * 48; }

void desenharMapa() {
  quadro.fillScreen(TFT_BLACK);
  quadro.fillRect(0, 0, 240, 240, COR_FUNDO);
  for (int i = 0; i <= 240; i += 48) {                     // grade discreta
    quadro.drawFastVLine(i, 0, 240, 0x1082);
    quadro.drawFastHLine(0, i, 240, 0x1082);
  }

  uint8_t dirs[4];
  uint8_t n = listarSaidas(dirs);
  int8_t destinoSel = n ? salas[salaAtual].saida[dirs[saidaEscolhida % n]] : -1;

  // corredores (só entre salas que o jogador já enxerga)
  for (uint8_t i = 0; i < qtdSalas; i++) {
    if (!salaVista(i)) continue;
    for (uint8_t d = 0; d < 4; d++) {
      int8_t j = salas[i].saida[d];
      if (j < 0 || j < i || !salaVista(j)) continue;
      bool sel = (i == salaAtual && j == destinoSel) || (j == salaAtual && i == destinoSel);
      uint16_t cor = sel ? COR_LARANJA : COR_CORREDOR;
      int x1 = px(salas[i].x), y1 = py(salas[i].y), x2 = px(salas[j].x), y2 = py(salas[j].y);
      quadro.drawLine(x1, y1, x2, y2, cor);
      if (x1 == x2) { quadro.drawLine(x1 - 1, y1, x2 - 1, y2, cor); quadro.drawLine(x1 + 1, y1, x2 + 1, y2, cor); }
      else          { quadro.drawLine(x1, y1 - 1, x2, y2 - 1, cor); quadro.drawLine(x1, y1 + 1, x2, y2 + 1, cor); }
    }
  }

  // salas
  quadro.setFont(&fonts::Font2);
  quadro.setTextDatum(middle_center);
  for (uint8_t i = 0; i < qtdSalas; i++) {
    if (!salaVista(i)) continue;                          // névoa total: nem aparece
    int cx = px(salas[i].x), cy = py(salas[i].y);
    if (salas[i].visitada) {
      quadro.fillRoundRect(cx - 15, cy - 15, 30, 30, 4, corDoTipo(salas[i]));
    } else {
      quadro.fillRoundRect(cx - 15, cy - 15, 30, 30, 4, COR_NEVOA);
      quadro.setTextColor(0x7BEF);
      quadro.drawString("?", cx, cy);
    }
    if (i == destinoSel) quadro.drawRoundRect(cx - 17, cy - 17, 34, 34, 5, COR_LARANJA);
    if (i == salaAtual) {                                 // o herói
      quadro.drawRoundRect(cx - 17, cy - 17, 34, 34, 5, TFT_WHITE);
      quadro.fillCircle(cx, cy, 7, COR_LARANJA);
      quadro.drawCircle(cx, cy, 7, TFT_BLACK);
    }
  }

  // painel de baixo
  Sala& s = salas[salaAtual];
  quadro.setTextDatum(top_left);
  quadro.setFont(&fonts::Font2);
  quadro.setTextColor(COR_LARANJA);
  char linha[40];
  snprintf(linha, sizeof(linha), "Area 1 - %s", nomeArea);
  quadro.drawString(linha, 8, 246);
  quadro.setFont(&fonts::Font4);
  quadro.setTextColor(TFT_WHITE);
  quadro.drawString(s.nome, 8, 264);
  quadro.setFont(&fonts::Font2);
  quadro.setTextColor(TFT_LIGHTGREY);
  quadro.drawString(evento, 8, 292);
  quadro.setTextDatum(top_right);
  quadro.setTextColor(0x632C);
  quadro.drawString(mapaDoSd ? "mapa: SD" : "mapa: embutido", 232, 246);
  if (temChave) { quadro.setTextColor(TFT_YELLOW); quadro.drawString("chave", 232, 292); }

  // linha do PEDAL: mostra na tela se os botões estão chegando
  quadro.setFont(&fonts::Font0);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(pedalConectado ? TFT_GREEN : TFT_RED);
  if (pedalConectado) snprintf(linha, sizeof(linha), "PEDAL OK %ddBm  %lu %s", sinalDbm, (unsigned long)botoesRecebidos, ultimoBotao);
  else                snprintf(linha, sizeof(linha), "SEM PEDAL");
  quadro.drawString(linha, 8, 311);
  bool somOk = tocando && caixaConectada;
  quadro.setTextDatum(top_right);
  quadro.setTextColor(somOk ? TFT_GREEN : TFT_RED);
  quadro.drawString(somOk ? "SOM OK" : (tocando ? "SEM CAIXA" : "SEM WAV"), 232, 311);

  quadro.pushSprite(0, 0);
}

// --- DESENHO: TELA PEQUENA (STATUS) -------------------------------------------------
uint16_t corCorrupcao() {
  if (corrupcao >= 67) return 0x8800;    // vermelho sangue
  if (corrupcao >= 34) return 0xB208;    // ferrugem
  return 0x8410;                         // cinza
}

void barra(int y, const char* rotulo, int valor, int maximo, uint16_t cor, bool chiado) {
  pequena.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  pequena.setFont(&fonts::Font0);
  pequena.setTextDatum(middle_left);
  pequena.drawString(rotulo, 2, y + 5);
  int largura = 112;
  int cheio = maximo > 0 ? (valor * largura) / maximo : 0;
  pequena.drawRect(34, y, largura + 2, 11, TFT_DARKGREY);
  pequena.fillRect(35, y + 1, cheio, 9, cor);
  pequena.fillRect(35 + cheio, y + 1, largura - cheio, 9, TFT_BLACK);
  if (chiado)                                           // estática na barra de Corrupção
    for (int k = 0; k < 10; k++) pequena.drawPixel(35 + random(cheio > 0 ? cheio : 1), y + 1 + random(9), TFT_WHITE);
}

void desenharStatus() {
  barra(4,  "VIDA", vida, vidaMax, 0x2D7A, false);
  barra(20, "MANA", mana, manaMax, 0x339F, false);
  barra(36, "CORR", corrupcao, 100, corCorrupcao(), corrupcao >= 67);
  pequena.setTextDatum(middle_left);
  pequena.setTextColor(COR_LARANJA, TFT_BLACK);
  char linha[28];
  snprintf(linha, sizeof(linha), "Sucata %-4d  Corr %3d  ", sucata, corrupcao);
  pequena.drawString(linha, 2, 62);
}

// ----------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  // espera a energia firmar antes de falar com as telas (na bateria elas não ligavam).
  // Se ainda falhar, um toque no botão (GPIO 42) religa as duas.
  delay(1500);
  pinMode(BOTAO_TOQUE, INPUT_PULLDOWN);   // se o fio do I/O soltar, lê LOW em vez de ruído

  // regra do t10: todos os CS em HIGH antes de ligar qualquer coisa
  pinMode(T20_CS, OUTPUT); digitalWrite(T20_CS, HIGH);
  pinMode(T09_CS, OUTPUT); digitalWrite(T09_CS, HIGH);
  pinMode(SD_CS, OUTPUT);  digitalWrite(SD_CS, HIGH);

  grande.init(); grande.setRotation(0);
  quadro.setPsram(true); quadro.setColorDepth(16);
  bool quadroOk = quadro.createSprite(240, 320) != nullptr;
  Serial.printf("[PSRAM] %u bytes · quadro da tela %s\n", (unsigned)ESP.getPsramSize(), quadroOk ? "OK" : "FALHOU");
  if (!quadroOk || ESP.getPsramSize() == 0) {
    Serial.println("[PSRAM] Marque Ferramentas > PSRAM > OPI PSRAM e grave de novo");
    grande.fillScreen(TFT_BLACK);
    grande.setTextColor(TFT_RED);
    grande.setFont(&fonts::Font2);
    grande.drawString("LIGUE A OPI PSRAM", 20, 150);
    delay(3000);
  }

  // regra do t10: o SD entra no SPI3 ANTES da tela 0.96"
  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  // tenta 20 MHz e, se falhar, mais devagar (igual ao t10)
  const uint32_t freqsSD[] = { 20000000, 10000000, 4000000 };
  for (uint32_t freq : freqsSD) {
    sdOk = SD.begin(SD_CS, spiSD, freq);
    if (sdOk) {
      break;
    }
    SD.end();
  }
  Serial.printf("[SD] %s\n", sdOk ? "OK" : "não montou");

  pequena.init();
  pequena.setRotation(3);                 // deitada 160x80 (calibrado em 21/12)
  pequena.setBrightness(255);
  pequena.fillScreen(TFT_BLACK);

  Serial1.setRxBufferSize(1024);
  Serial1.setTxBufferSize(8192);          // cabe a música enquanto a tela desenha
  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);

  carregarMapa();
  recomecar();

  bool ok = iniciarRadio();
  Serial.printf("[RADIO] ESP-NOW %s\n", ok ? "OK" : "FALHOU");
  desenharMapa();
  desenharStatus();
}

// Botão de toque: religa as duas telas do zero (para quando elas não ligam na bateria)
void reiniciarTelas() {
  Serial.println("[TELAS] Botao: reiniciando as duas telas");
  grande.init();
  grande.setRotation(0);
  pequena.init();
  pequena.setRotation(3);
  pequena.setBrightness(255);
  pequena.fillScreen(TFT_BLACK);
  desenharMapa();
  desenharStatus();
}

void lerBotaoToque() {
  // só vale depois de 300 ms encostado: um pulso falso não reinicia as telas no meio do jogo
  static uint32_t desde = 0;
  static bool jaReiniciou = false;
  if (digitalRead(BOTAO_TOQUE) == LOW) {             // TTP223: HIGH enquanto encosta
    desde = 0;
    jaReiniciou = false;
    return;
  }
  if (desde == 0) {
    desde = millis();
  }
  if (!jaReiniciou && millis() - desde >= 300) {
    jaReiniciou = true;
    reiniciarTelas();
  }
}

// Faz o que o botão manda. Serve para o PEDAL e para o teclado do Monitor Serial.
void usarBotao(uint8_t botao, uint8_t acao, int8_t giro) {
  uint8_t dirs[4];
  uint8_t n = listarSaidas(dirs);

  if (n == 1 && (botao == B_CIMA || botao == B_BAIXO || botao == B_ENC_GIRO)) {
    strlcpy(evento, "So 1 saida: OK", sizeof(evento));   // não tem outra saída para escolher
    return;
  }

  switch (botao) {
    case B_CIMA:
      if (n) saidaEscolhida = (saidaEscolhida + n - 1) % n;
      break;
    case B_BAIXO:
      if (n) saidaEscolhida = (saidaEscolhida + 1) % n;
      break;
    case B_ENC_GIRO:
      if (n) saidaEscolhida = (saidaEscolhida + n + (giro > 0 ? 1 : -1)) % n;
      break;
    case B_OK:
    case B_ENC_SW:
      if (acao == CLIQUE) tentarAndar();
      break;
    case B_MENU:
      if (acao == CLIQUE) {
        corrupcao = min(100, corrupcao + 10);
        snprintf(evento, sizeof(evento), "Corrupcao %d", corrupcao);
      }
      break;
    case B_VOLTAR:
      if (acao == SEGUROU) {
        recomecar();
        strlcpy(evento, "Mapa reiniciado", sizeof(evento));
      }
      break;
  }
}

void mostrarInfo() {
  Serial.printf("[INFO] sinal %d dBm · sala %d · saida %d · mapa %s · pedal %s · botoes %lu · toque %d · memoria %u\n",
                sinalDbm, salaAtual, saidaEscolhida, mapaDoSd ? "SD" : "embutido", pedalConectado ? "OK" : "sem sinal",
                (unsigned long)botoesRecebidos, digitalRead(BOTAO_TOQUE), (unsigned)ESP.getFreeHeap());
}

bool lerTeclado() {
  bool usou = false;
  while (Serial.available()) {
    char c = Serial.read();
    usou = true;
    if (c == 'w')      usarBotao(B_CIMA, CLIQUE, 0);
    else if (c == 's') usarBotao(B_BAIXO, CLIQUE, 0);
    else if (c == 'e') usarBotao(B_OK, CLIQUE, 0);
    else if (c == 'm') usarBotao(B_MENU, CLIQUE, 0);
    else if (c == 'r') usarBotao(B_VOLTAR, SEGUROU, 0);
    else {
      usou = false;
      if (c == 'i') mostrarInfo();
      if (c == '+' && volumeMusica < 10) { volumeMusica++; enviarVolume(); }
      if (c == '-' && volumeMusica > 0)  { volumeMusica--; enviarVolume(); }
    }
  }
  return usou;
}

void loop() {
  uint32_t agora = millis();
  bool mudou = false;

  cuidarDoSom();
  lerBotaoToque();
  if (lerTeclado()) {
    mudou = true;
  }
  static bool somAntes = false;
  if ((tocando && caixaConectada) != somAntes) {
    somAntes = !somAntes;
    Serial.println(somAntes ? "== CAIXA tocando ==" : "== CAIXA SEM SINAL ==");
    mudou = true;
  }

  Mensagem m;
  while (pegarDaFila(m)) {
    if (m.tipo != MSG_BOTAO || m.botao > B_ENC_GIRO) continue;
    static uint32_t ultimoContador = 0;
    if (m.contador == ultimoContador) continue;   // repetição do mesmo aperto: já contou
    ultimoContador = m.contador;
    botoesRecebidos++;
    strlcpy(ultimoBotao, NOME_BOTAO[m.botao], sizeof(ultimoBotao));
    Serial.printf("[PEDAL] %s%s\n", ultimoBotao, m.acao == SEGUROU ? " (segurou)" : "");
    usarBotao(m.botao, m.acao, m.giro);
    mudou = true;
  }

  static uint32_t ultimoAviso = 0;
  if (chegouEstranho && agora - ultimoAviso >= 3000) {
    chegouEstranho = false;
    ultimoAviso = agora;
    Serial.printf("[RADIO] Mensagem recusada de %02X:%02X:%02X:%02X:%02X:%02X, %d bytes (espero %d)\n",
                  macEstranho[0], macEstranho[1], macEstranho[2], macEstranho[3], macEstranho[4], macEstranho[5],
                  tamEstranho, (int)sizeof(Mensagem));
  }

  // ping + status da conexão
  static uint32_t ultimoPing = 0;
  if (agora - ultimoPing >= 300) { ultimoPing = agora; enviarParaE(MSG_PING); }
  // repete o texto do LCD a cada segundo: se um se perder, o próximo conserta
  static uint32_t ultimoLcd = 0;
  if (agora - ultimoLcd >= 1000) { ultimoLcd = agora; enviarLcd(); }
  // usa millis() de novo: o rádio pode ter recebido algo depois do "agora" lá de cima
  uint32_t contato = ultimoContatoE;
  bool conectado = contato && (millis() - contato < 3000);
  if (conectado != pedalConectado) {
    pedalConectado = conectado;
    Serial.println(conectado ? "== Placa E CONECTADA ==" : "== Placa E SEM SINAL ==");
    mudou = true;                           // manda o LCD atual e atualiza a linha do PEDAL na tela
  }

  if (mudou) {
    desenharMapa();
    cuidarDoSom();                          // desenhar demora: aproveita e manda mais música
    desenharStatus();
    enviarLcd();
  }

  // a barra de Corrupção "chia" sozinha quando está alta
  static uint32_t ultimoChiado = 0;
  if (corrupcao >= 67 && agora - ultimoChiado >= 150) { ultimoChiado = agora; desenharStatus(); }
}
