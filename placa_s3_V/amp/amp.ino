// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// AMP · Placa V (console) — o jogo inteiro roda aqui
// Grave o PEDAL na Placa E e deixe a CAIXA (som) com o t11_mistura_toca.
//
// Arquivos desta pasta:
//   amp.ino          mapa, música, rádio e telas
//   batalha.h        a luta: inimigos, habilidades, itens e números do jogo
//   imagens.h        lê os monstros do cartão e desenha a cena
//   mapas_padrao.h   mapas de reserva, se faltar o arquivo no cartão
//
// No mapa (Placa E):                      Na luta:
//   CIMA / BAIXO / girar = saída            CIMA / BAIXO / girar = opção
//   OK = anda                               OK = confirma, acerta a barra, defende
//   MENU = usar item                        VOLTAR = volta no menu
//   VOLTAR (segurar 2 s) = novo jogo
//
// Sem o PEDAL dá para jogar pelo Monitor Serial (115200), uma letra por vez:
//   w = CIMA   s = BAIXO   e = OK   v = VOLTAR   m = MENU   r = novo jogo
//   + / - = volume da música   i = informações
//   l = lutar já com um monstro desta área   c = chefe desta área   p = próxima área (para testar)
//
// No cartão: /mapas/area1.json a area5.json · /sprites/*.spr · /som/fabrica.wav e chefe.wav
//   (opcionais: /som/area2.wav ... area5.wav e /som/batalha.wav)
// Fio do som: AMP 39 (TX) -> CAIXA 16 · AMP 40 (RX) <- CAIXA 17 · GND com GND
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
#include "../../comum/provas.h"     // as provas da luta: iguais nas duas placas
#include "clima.h"                  // calor, frio, seco e molhado

#include "mapas_padrao.h"           // mapas de reserva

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
      c.rgb_order  = false;   // era true: o laranja saía azul (foto de 26/12)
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
  bool resolvida;            // baú aberto, chave pega, monstro vencido
  int8_t inimigo;            // número na tabela INIMIGOS, ou -1
};
Sala salas[MAX_SALAS];
uint8_t qtdSalas = 0;
char nomeArea[24] = "";
int8_t salaAtual = 0, salaInicio = 0, salaAnterior = 0;
int area = 1;
uint8_t saidaEscolhida = 0;  // índice dentro da lista de saídas existentes

// --- JOGADOR (nível, ataque e defesa ficam no batalha.h) ------------------------
int vida = 40, vidaMax = 40, mana = 10, manaMax = 10, corrupcao = 0, sucata = 0;
bool temChave = false;
char evento[17] = "";        // linha 2 do LCD

bool sdOk = false;
bool mapaDoSd = false;
bool cartaoCaiu = false;     // não abriu ao ligar ou parou no meio: o jogo tenta religar sozinho
bool fimDeJogo = false;
bool trocando = false;

// menu de itens no mapa
bool menuAberto = false;
uint8_t menuOpcao = 0;

// o que volta quando você morre: o estado do último altar
struct Altar { int8_t sala; uint32_t xp; int sucata; uint32_t vencidos; };
Altar altar = { 0, 0, 0, 0 };
bool altarLimpou = false;    // o altar baixa a Corrupção uma vez por área
// o que ficou no chão onde você morreu
struct FitaPerdida { int8_t sala; uint32_t xp; int sucata; };
FitaPerdida fitaPerdida = { -1, 0, 0 };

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

// um aviso curto na linha de baixo do LCD; depois volta o texto da sala
char avisoTexto[17] = "";
uint32_t avisoAte = 0;
void avisar(const char* t, uint16_t ms) {
  strlcpy(avisoTexto, t, sizeof(avisoTexto));
  avisoAte = millis() + ms;
}

// o acontecimento que o LCD do PEDAL vai animar (AnimLcd, no mensagem.h)
uint8_t lcdAnim = LCD_NADA, lcdValor = 0;
uint32_t lcdNumero = 0, lcdInicio = 0;
bool lcdRepetir = false;                 // manda duas vezes: se uma se perder, a outra chega

void animarLcd(uint8_t qual, int valor) {
  lcdAnim = qual;
  lcdValor = valor;
  lcdNumero++;
  lcdInicio = millis();
  lcdRepetir = true;
}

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
  if (sdOk && !tocando && !SD.exists("/som")) cartaoCaiu = true;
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
    cartaoCaiu = true;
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
  // enquanto couber no buffer do fio: na luta a tela demora e a música não pode falhar
  for (uint8_t i = 0; i < 14 && tocando && creditos > 0 && Serial1.availableForWrite() > 600; i++) {
    creditos--;
    enviarPedaco();
  }
  // 2 s sem a CAIXA pedir nada: ela ligou depois ou reiniciou. Avisa de novo.
  if (tocando && millis() - ultimoCredito > 2000) {
    caixaConectada = false;
    avisarInicio();
  }
}

#include "imagens.h"
#include "icones.h"
#include "batalha.h"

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
    sala.inimigo = -1;
    if (!strcmp(sala.tipo, "chefe")) sala.inimigo = CHEFE_DA_AREA(area);
    else if (!strcmp(sala.tipo, "inimigo")) {
      sala.inimigo = COMUM_DA_AREA(area, id);
      const char* qual = s["inimigo"] | "";
      for (uint8_t n = 0; n < QTD_AREAS * 4; n++) if (!strcmp(qual, INIMIGOS[n].chave)) sala.inimigo = n;
    }
    if (id + 1 > qtdSalas) qtdSalas = id + 1;
  }
  return qtdSalas > 0;
}

void carregarMapa() {
  JsonDocument doc;
  char caminho[24];
  snprintf(caminho, sizeof(caminho), "/mapas/area%d.json", area);
  mapaDoSd = false;
  if (sdOk && SD.exists(caminho)) {
    File f = SD.open(caminho);
    DeserializationError erro = deserializeJson(doc, f);
    f.close();
    if (!erro && lerMapa(doc)) { mapaDoSd = true; Serial.printf("[MAPA] %s do SD\n", caminho); return; }
    Serial.printf("[MAPA] Erro no JSON do SD: %s -> usando o mapa de reserva\n", erro.c_str());
  }
  deserializeJson(doc, MAPAS_PADRAO[area - 1]);
  lerMapa(doc);
  Serial.printf("[MAPA] Area %d: mapa de reserva\n", area);
}

// toca o primeiro arquivo que existir
void tocarUma(const char* preferida, const char* reserva) {
  tocarMusica(sdOk && SD.exists(preferida) ? preferida : reserva);
}

void musicaDoMapa() {
  static const char* DA_AREA[] = { "/som/fabrica.wav", "/som/area2.wav", "/som/area3.wav", "/som/area4.wav", "/som/area5.wav" };
  tocarUma(DA_AREA[area - 1], "/som/fabrica.wav");
}

// Mau contato no cartão: tenta de novo sem travar o jogo. Vale também se ele não abriu ao ligar.
// Cada tentativa que falha espera mais que a anterior: 4 s, 8 s, 16 s e depois a cada 20 s.
void cuidarDoCartao() {
  static uint32_t ultima = 0, espera = 4000;
  static bool devagar = false;
  if (!cartaoCaiu || momentoPreciso() || trocando || millis() - ultima < espera) return;
  if (wav) wav.close();
  tocando = false;
  SD.end();
  sdOk = SD.begin(SD_CS, spiSD, devagar ? 4000000 : 20000000);
  devagar = !devagar;
  ultima = millis();
  Serial.printf("[SD] Religando o cartao: %s\n", sdOk ? "voltou" : "ainda nao");
  if (!sdOk) { espera = min<uint32_t>(espera * 2, 20000); return; }
  espera = 4000;
  cartaoCaiu = false;

  // voltou com o jogo no começo: troca o mapa de reserva pelo do cartão
  int andadas = 0;
  for (uint8_t i = 0; i < qtdSalas; i++) andadas += salas[i].visitada;
  if (!mapaDoSd && area == 1 && andadas <= 1 && !lutando() && xpTotal == 0) {
    musicaAtual = "";
    recomecar();
    return;
  }
  const char* musica = musicaAtual;
  musicaAtual = "";
  tocarMusica(musica);
  if (lutando()) carregarImagensDaLuta();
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

uint32_t inimigosVencidos() {
  uint32_t v = 0;
  for (uint8_t i = 0; i < qtdSalas; i++) if (salas[i].inimigo >= 0 && salas[i].resolvida) v |= 1UL << i;
  return v;
}

void guardarNoAltar(int8_t sala) {
  altar.sala = sala;
  altar.xp = xpTotal;
  altar.sucata = sucata;
  altar.vencidos = inimigosVencidos();
}

void pegarFita() {
  if (fitaPerdida.sala != salaAtual) return;
  xpTotal += fitaPerdida.xp * 3 / 4;                 // recupera 75%
  sucata += fitaPerdida.sucata * 3 / 4;
  fitaPerdida.sala = -1;
  calcularAtributos();
  strlcpy(evento, "Achou sua fita!", sizeof(evento));
  animarLcd(LCD_FITA, 0);
  tocarEfeito(FX_ALTAR);
}

void abrirBau(Sala& s) {
  s.resolvida = true;
  sucata += 10 * area;
  int qual = (salaAtual + area) % 3;
  itens[qual] = min(9, itens[qual] + 1);
  if (itens[0] == 0) itens[0] = 1;                   // nunca deixa você sem nenhum óleo
  const char* CURTO[] = { "Oleo", "Bateria", "Antiest." };
  snprintf(evento, sizeof(evento), "+%dS$ +1 %s", 10 * area, CURTO[qual]);
  animarLcd(LCD_BAU, 0);
  tocarEfeito(FX_MOEDA);
}

void entrarNaSala(int8_t id) {
  Sala& s = salas[id];
  bool primeira = !s.visitada;
  if (id != salaAtual) salaAnterior = salaAtual;
  salaAtual = id;
  s.visitada = true;
  saidaEscolhida = 0;
  menuAberto = false;
  strlcpy(evento, s.texto, sizeof(evento));
  if (!trocando) {                                   // a caminhada: medo no escuro, calma na luz, e a raiva esfria
    if (temLuz(LUZ_ESCURO)) {
      mudarCorrupcao(MEDO_POR_SALA);
      avisar("Esta escuro aqui", 1700);
    } else if (primeira && temLuz(LUZ_TEM_QUARTO)) {
      mudarCorrupcao(-CALMA_POR_SALA);
    }
    mudarRaiva(-8);
  }

  if (s.inimigo >= 0 && !s.resolvida) {
    Serial.printf("[SALA %d] %s | LUTA\n", id, s.nome);
    if (!strcmp(s.tipo, "chefe")) tocarMusica("/som/chefe.wav");
    else tocarUma("/som/batalha.wav", "/som/chefe.wav");
    comecarLuta(s.inimigo, area);
    return;
  }
  if (!strcmp(s.tipo, "bau") && !s.resolvida) abrirBau(s);
  else if (!strcmp(s.tipo, "chave") && !s.resolvida) { s.resolvida = true; temChave = true; strlcpy(evento, "Pegou a chave!", sizeof(evento)); animarLcd(LCD_CHAVE, 0); tocarEfeito(FX_MOEDA); }
  else if (!strcmp(s.tipo, "altar")) {
    vida = vidaMax;
    mana = manaMax;
    raiva = 0;
    if (!altarLimpou && corrupcao > 0) {
      altarLimpou = true;
      mudarCorrupcao(-10);
      strlcpy(evento, "Curado! -10 CORR", sizeof(evento));
    } else {
      strlcpy(evento, "Vida/mana cheias", sizeof(evento));
    }
    animarLcd(LCD_ALTAR, 0);
    tocarEfeito(FX_ALTAR);
  }
  else if (!strcmp(s.tipo, "porta") && primeira) { strlcpy(evento, "Chave usada!", sizeof(evento)); animarLcd(LCD_CHAVE, 0); tocarEfeito(FX_CRITICO); }
  else if (s.inimigo >= 0) strlcpy(evento, "So restou sucata", sizeof(evento));

  pegarFita();
  if (!strcmp(s.tipo, "altar")) guardarNoAltar(id);
  musicaDoMapa();
  Serial.printf("[SALA %d] %s | %s\n", id, s.nome, evento);
}

void tentarAndar() {
  uint8_t dirs[4];
  uint8_t n = listarSaidas(dirs);
  if (!n) return;
  int8_t destino = salas[salaAtual].saida[dirs[saidaEscolhida % n]];
  Sala& d = salas[destino];
  if (d.tranca && !d.visitada && !temChave) { strlcpy(evento, "Porta trancada!", sizeof(evento)); animarLcd(LCD_TRANCADA, 0); tocarEfeito(FX_DANO); return; }
  entrarNaSala(destino);
}

// --- TROCA DE MAPA: o mau contato do fio -------------------------------------------
// 1. a tela de antes vai se corrompendo   2. o nome da área aparece no chiado
// 3. o mapa novo surge torto e firma. O desenho do defeito muda no máximo 3 vezes
// por segundo: piscar mais rápido que isso faz mal para quem tem epilepsia.
#define TROCA_FIM1 1000
#define TROCA_FIM2 2300
#define TROCA_FIM3 3300
#define TROCA_RITMO 340
uint32_t trocaInicio = 0;
uint16_t* telaAntiga = nullptr;

void comecarTroca() {
  static bool primeira = true;               // ao ligar não existe tela de antes
  size_t bytes = 240UL * 320 * 2;
  if (!telaAntiga) telaAntiga = (uint16_t*)ps_malloc(bytes);
  if (telaAntiga) memcpy(telaAntiga, quadro.getBuffer(), bytes);
  trocaInicio = millis() - (primeira || !telaAntiga ? TROCA_FIM1 : 0);
  primeira = false;
  trocando = true;
  animarLcd(LCD_TROCA, 0);
  tocarEfeito(FX_DANO);
}

void pintarNomeDaArea() {
  quadro.fillScreen(TFT_BLACK);
  uint16_t* p = (uint16_t*)quadro.getBuffer();
  for (int i = 0; i < 9000; i++) {            // chiado de TV fora do ar
    uint32_t s = sortear();
    uint16_t cinza = escurecer(0xBDF7, 5 + (s >> 20) % 18);
    p[s % (240UL * 320)] = __builtin_bswap16(cinza);
  }
  char t[16];
  snprintf(t, sizeof(t), "AREA %d", area);
  quadro.fillRect(0, 118, 240, 84, TFT_BLACK);
  quadro.setTextDatum(middle_center);
  quadro.setFont(&fonts::Font4);
  quadro.setTextSize(2);
  quadro.setTextColor(COR_LARANJA);
  quadro.drawString(t, 120, 146);
  quadro.setTextSize(1);
  quadro.setTextColor(TFT_WHITE);
  quadro.drawString(nomeArea, 120, 184);
}

// a tela pequena também perde o contato
void estragarTelaPequena() {
  static const uint16_t CORES[] = { 0x07E0, 0xF81F, 0x001F, 0xFFE0, 0x0000, 0x8410 };
  for (uint8_t i = 0; i < 9; i++) pequena.fillRect(random(-60, 60), random(0, 80), 160, random(1, 7), CORES[random(0, 6)]);
}

// o chiado e o texto torto do LCD são feitos lá no PEDAL
void lcdDaTroca(char* l1, char* l2) {
  snprintf(l1, 17, "AREA %d", area);
  strlcpy(l2, nomeArea, 17);
}

void desenharTroca() {
  uint32_t passou = millis() - trocaInicio;
  uint16_t* tela = (uint16_t*)quadro.getBuffer();
  uint8_t forca;
  if (passou < TROCA_FIM1) {
    memcpy(tela, telaAntiga, 240UL * 320 * 2);
    forca = 90 + passou * 165 / TROCA_FIM1;
  } else if (passou < TROCA_FIM2) {
    pintarNomeDaArea();
    uint32_t meio = passou - TROCA_FIM1;      // firma no meio, para dar tempo de ler
    forca = meio < 340 ? 200 : meio < 1020 ? 0 : 200;
  } else if (passou < TROCA_FIM3) {
    pintarMapa();
    forca = 220 - (passou - TROCA_FIM2) * 200 / (TROCA_FIM3 - TROCA_FIM2);
  } else {
    trocando = false;
    free(telaAntiga);
    telaAntiga = nullptr;
    desenharMapa();
    pequena.fillScreen(TFT_BLACK);
    desenharStatus();
    enviarLcd();
    return;
  }
  uint32_t padrao = passou / TROCA_RITMO;
  if (forca) ruidoDoFio(tela, forca, padrao + trocaInicio, 320);
  quadro.pushSprite(0, 0);

  static uint32_t ultimo = 0;
  if (padrao + trocaInicio != ultimo) {
    ultimo = padrao + trocaInicio;
    estragarTelaPequena();
  }
}

// carrega a área e põe você na entrada dela
void irParaArea(int qual) {
  comecarTroca();
  area = qual;
  temChave = false;
  altarLimpou = false;
  desgaste = 0;
  fitaPerdida.sala = -1;
  carregarMapa();
  salaAtual = salaAnterior = salaInicio;
  entrarNaSala(salaInicio);
  guardarNoAltar(salaInicio);
}

void recomecar() {
  luta = Luta();
  fimDeJogo = false;
  xpTotal = 0;
  corrupcao = 0;
  raiva = 0;
  sucata = 0;
  itens[0] = 2;
  itens[1] = 1;
  itens[2] = 0;
  for (bool& c : chefeVencido) c = false;
  calcularAtributos();
  vida = vidaMax;
  mana = manaMax;
  irParaArea(1);
}

// morreu: volta ao último altar e deixa uma Fita Perdida onde caiu (design.md 11.1)
void rebobinar() {
  uint32_t ganhoXp = xpTotal - altar.xp;
  int ganhoSucata = max(0, sucata - altar.sucata);
  int quarto = altar.sucata / 4;
  fitaPerdida.sala = salaAtual;
  fitaPerdida.xp = ganhoXp;
  fitaPerdida.sucata = ganhoSucata + quarto;
  xpTotal = altar.xp;
  sucata = altar.sucata - quarto;
  altar.sucata = sucata;
  for (uint8_t i = 0; i < qtdSalas; i++)
    if (salas[i].inimigo >= 0) salas[i].resolvida = altar.vencidos & (1UL << i);
  calcularAtributos();
  vida = vidaMax;
  mana = manaMax;
  if (itens[0] == 0) itens[0] = 1;
  luta = Luta();
  salaAtual = altar.sala;
  entrarNaSala(altar.sala);
  strlcpy(evento, "Fita rebobinada", sizeof(evento));
  animarLcd(LCD_REBOBINA, 0);
}

// chamada pelo batalha.h quando a luta termina e você aperta OK
void sairDaLuta(uint8_t fim) {
  bool eraChefe = luta.chefe;
  if (treino) {                                      // luta chamada pelo teclado: não vale para o jogo
    treino = false;
    raiva = 0;
    vida = vidaMax;
    mana = manaMax;
    luta = Luta();
    soltarImagem(monstro);
    musicaDoMapa();
    pequena.fillScreen(TFT_BLACK);
    enviarOled();
    enviarOled();
    return;
  }
  soltarImagem(monstro);
  if (fim == LUTA_MORREU) {
    rebobinar();
  } else if (fim == LUTA_FUGIU) {
    luta = Luta();
    int8_t volta = salaAnterior;
    entrarNaSala(volta);
    strlcpy(evento, "Voce fugiu", sizeof(evento));
    animarLcd(LCD_FUGIU, 0);
  } else {
    luta = Luta();
    salas[salaAtual].resolvida = true;
    if (eraChefe && area == QTD_AREAS) {
      fimDeJogo = true;
      strlcpy(evento, "SILENCIO.", sizeof(evento));
      animarLcd(LCD_FIM, 0);
    } else if (eraChefe) {
      pegarFita();                                   // se você já tinha morrido para ele
      irParaArea(area + 1);
    } else {
      strlcpy(evento, "Sala limpa", sizeof(evento));
      pegarFita();
      musicaDoMapa();
    }
  }
  pequena.fillScreen(TFT_BLACK);
  enviarOled();
  enviarOled();                                      // se um se perder, o OLED não fica preso na luta
}

// --- TEXTO DO LCD -----------------------------------------------------------------
void montarLcd(char* l1, char* l2) {
  uint8_t dirs[4];
  uint8_t n = listarSaidas(dirs);
  if (lutando()) { lcdDaLuta(l1, l2); return; }
  if (trocando) { lcdDaTroca(l1, l2); return; }
  if (fimDeJogo) { strcpy(l1, "FIM DO LADO A"); strcpy(l2, "OK: novo jogo"); return; }
  if (menuAberto) {
    if (menuOpcao < 3) snprintf(l1, 17, "\3%-12s x%d", NOME_ITEM[menuOpcao], itens[menuOpcao]);   // \3 = ícone do frasco
    else snprintf(l1, 17, ">Nv%d  XP %lu", nivel, (unsigned long)xpTotal);
    strlcpy(l2, evento, 17);
    return;
  }
  char* p = l1;
  for (uint8_t i = 0; i < n; i++) {
    bool sel = (i == saidaEscolhida % n);
    *p++ = sel ? '[' : ' ';
    *p++ = SIMBOLO[dirs[i]];
    *p++ = sel ? ']' : ' ';
  }
  *p = 0;
  strlcpy(l2, avisoAte ? avisoTexto : evento, 17);
}

// tem monstro na sala ao lado? 0 não, 1 sim, 2 é o chefe (o coração do LCD acelera)
uint8_t perigoPerto() {
  if (lutando() || trocando || menuAberto || fimDeJogo) return SEM_DESCANSO;
  uint8_t perigo = 0;
  for (int8_t v : salas[salaAtual].saida) {
    if (v < 0 || salas[v].inimigo < 0 || salas[v].resolvida) continue;
    perigo = max(perigo, (uint8_t)(strcmp(salas[v].tipo, "chefe") ? 1 : 2));
  }
  return perigo;
}

void enviarLcd() {
  Mensagem m = {};
  m.tipo = MSG_LCD;
  montarLcd(m.linha1, m.linha2);
  m.botao = lcdAnim;
  m.contador = lcdNumero;
  m.umidade = millis() - lcdInicio;
  m.giro = area;
  m.temperatura = corrupcao;
  m.acao = perigoPerto() | (lcdValor << 4);
  esp_now_send(macPlacaE, (uint8_t*)&m, sizeof(Mensagem));
}

// --- DESENHO: TELA GRANDE (MAPA) ---------------------------------------------------
uint16_t corDoTipo(const Sala& s) {
  if (s.inimigo >= 0 && s.resolvida) return 0x39C7;       // monstro vencido: cinza escuro
  if (!strcmp(s.tipo, "inicio"))  return TFT_LIGHTGREY;
  if (!strcmp(s.tipo, "inimigo")) return 0xB104;          // vermelho ferrugem
  if (!strcmp(s.tipo, "bau"))     return s.resolvida ? 0x6B4D : 0xDDA0;
  if (!strcmp(s.tipo, "altar"))   return 0x2D7A;          // verde-água
  if (!strcmp(s.tipo, "chave"))   return s.resolvida ? 0x6B4D : TFT_YELLOW;
  if (!strcmp(s.tipo, "porta"))   return 0x9A60;          // marrom
  if (!strcmp(s.tipo, "chefe"))   return 0x780F;          // roxo
  return 0x4A69;                                          // vazio
}

int noX(int8_t x) { return 24 + x * 48; }
int noY(int8_t y) { return 24 + y * 48; }

void pintarFinal() {
  quadro.fillScreen(TFT_BLACK);
  quadro.setTextDatum(middle_center);
  quadro.setFont(&fonts::Font4);
  quadro.setTextColor(COR_LARANJA);
  quadro.drawString("SILENCIO.", 120, 90);
  quadro.setFont(&fonts::Font2);
  quadro.setTextColor(TFT_LIGHTGREY);
  quadro.drawString("O Maestro parou de reger.", 120, 130);
  char t[40];
  snprintf(t, sizeof(t), "Nivel %d   Corrupcao %d", nivel, corrupcao);
  quadro.drawString(t, 120, 156);
  quadro.setTextColor(TFT_WHITE);
  quadro.drawString("RUIDO - uma MIXTAPE de terror", 120, 220);
  quadro.setTextColor(0x8410);
  quadro.drawString("OK: comecar outra vez", 120, 260);
}

// só desenha na memória: quem chama decide quando mandar para a tela
void pintarMapa() {
  if (fimDeJogo) { pintarFinal(); return; }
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
      int x1 = noX(salas[i].x), y1 = noY(salas[i].y), x2 = noX(salas[j].x), y2 = noY(salas[j].y);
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
    int cx = noX(salas[i].x), cy = noY(salas[i].y);
    if (salas[i].visitada) {
      quadro.fillRoundRect(cx - 15, cy - 15, 30, 30, 4, corDoTipo(salas[i]));
    } else {
      quadro.fillRoundRect(cx - 15, cy - 15, 30, 30, 4, COR_NEVOA);
      quadro.setTextColor(0x7BEF);
      quadro.drawString("?", cx, cy);
    }
    if (i == fitaPerdida.sala) {                          // a fita que ficou para trás
      quadro.fillRect(cx - 9, cy + 5, 18, 10, TFT_BLACK);
      quadro.drawRect(cx - 9, cy + 5, 18, 10, COR_LARANJA);
      quadro.drawCircle(cx - 4, cy + 10, 2, TFT_WHITE);
      quadro.drawCircle(cx + 4, cy + 10, 2, TFT_WHITE);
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
  snprintf(linha, sizeof(linha), "%d - %s", area, nomeArea);
  quadro.drawString(linha, 8, 246);
  quadro.setFont(&fonts::Font4);
  quadro.setTextColor(TFT_WHITE);
  quadro.drawString(s.nome, 8, 264);
  quadro.setFont(&fonts::Font2);
  quadro.setTextColor(TFT_LIGHTGREY);
  if (menuAberto && menuOpcao < 3) snprintf(linha, sizeof(linha), "%s x%d: %s", NOME_ITEM[menuOpcao], itens[menuOpcao], AJUDA_ITEM[menuOpcao]);
  else if (menuAberto) {
    int sobra;
    nivelDoXp(xpTotal, &sobra);
    snprintf(linha, sizeof(linha), "Nivel %d (XP %d/%d) At %d Df %d", nivel, sobra, 5 * nivel * nivel, ataque, defesa);
  }
  else strlcpy(linha, evento, sizeof(linha));
  if (menuAberto) quadro.setTextColor(TFT_YELLOW);
  quadro.drawString(linha, 8, 292);
  quadro.setTextDatum(top_right);
  quadro.setTextColor(0x632C);
  if (temLuz(LUZ_ESCURO)) { quadro.setTextColor(0xB45F); quadro.drawString("ESCURO: XP +25%", 232, 246); }
  else if (!mapaDoSd) quadro.drawString("mapa: embutido", 232, 246);
  else if (clima.vale()) {
    snprintf(linha, sizeof(linha), "%.0fC %.0f%% %s", clima.temperatura, clima.umidade, clima.nome());
    quadro.drawString(linha, 232, 246);
  }
  if (temChave && !menuAberto) { quadro.setTextColor(TFT_YELLOW); quadro.drawString("chave", 232, 292); }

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

}

void desenharMapa() {
  pintarMapa();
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
  char linha[28];
  if (lutando()) {
    barra(0,  "INIM", luta.vida, luta.vidaMax, TFT_RED, false);
    barra(13, "VIDA", vida, vidaMax, 0x2E68, false);
    barra(26, "MANA", mana, manaMax, 0x339F, false);
    barra(39, "CORR", corrupcao, 100, corCorrupcao(), corrupcao >= 67);
    barra(52, "RAIV", raiva, 100, raiva >= 100 ? TFT_YELLOW : raiva >= 50 ? COR_LARANJA : 0x9A00, false);
  } else {
    int sobra;
    nivelDoXp(xpTotal, &sobra);
    barra(0,  "VIDA", vida, vidaMax, 0x2E68, false);
    barra(16, "MANA", mana, manaMax, 0x339F, false);
    barra(32, "CORR", corrupcao, 100, corCorrupcao(), corrupcao >= 67);
    barra(48, "XP",   sobra, 5 * nivel * nivel, COR_LARANJA, false);
  }
  pequena.setTextDatum(middle_left);
  pequena.setTextColor(COR_LARANJA, TFT_BLACK);
  snprintf(linha, sizeof(linha), "Nv%-2d S$%-4d O%d B%d A%d ", nivel, sucata, itens[0], itens[1], itens[2]);
  pequena.drawString(linha, 2, 73);
}

// ----------------------------------------------------------------------------
// Sem PSRAM o mapa e a música funcionam, mas as imagens não cabem: melhor parar e dizer
void avisarMemoria() {
#ifdef BOARD_HAS_PSRAM
  const char* L[] = { "A placa nao achou a PSRAM", "A opcao da IDE esta certa.", "Tire e ponha o USB.", "Se continuar, me avise." };
#else
  const char* L[] = { "GRAVADO SEM PSRAM", "Na Arduino IDE, Ferramentas:", "PSRAM > OPI PSRAM", "e grave o amp.ino de novo" };
#endif
  grande.fillScreen(TFT_BLACK);
  grande.setFont(&fonts::Font2);
  for (uint8_t i = 0; i < 4; i++) {
    grande.setTextColor(i ? TFT_WHITE : TFT_RED);
    grande.drawString(L[i], 14, 100 + i * 26);
  }
  while (true) {
    Serial.printf("[PSRAM] %s. %s %s %s\n", L[0], L[1], L[2], L[3]);
    delay(3000);
  }
}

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
  if (!quadroOk || ESP.getPsramSize() == 0) avisarMemoria();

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
  cartaoCaiu = !sdOk;
  Serial.printf("[SD] %s\n", sdOk ? "OK" : "não montou: encaixe o cartao, eu continuo tentando");

  pequena.init();
  pequena.setRotation(3);                 // deitada 160x80 (calibrado em 21/12)
  pequena.setBrightness(255);
  pequena.fillScreen(TFT_BLACK);

  Serial1.setRxBufferSize(1024);
  Serial1.setTxBufferSize(8192);          // cabe a música enquanto a tela desenha
  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);

  recomecar();

  bool ok = iniciarRadio();
  Serial.printf("[RADIO] ESP-NOW %s\n", ok ? "OK" : "FALHOU");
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
  luta.painelMudou = true;
  if (!lutando() && !trocando) desenharMapa();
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
  bool ok = botao == B_OK || botao == B_ENC_SW;
  if (trocando) return;                              // espera o contato firmar
  if (lutando()) { botaoDaLuta(botao, acao, giro); return; }
  if (fimDeJogo) { if (ok) recomecar(); return; }
  if (menuAberto) {
    int mover = botao == B_CIMA ? -1 : botao == B_BAIXO ? 1 : botao == B_ENC_GIRO ? (giro > 0 ? 1 : -1) : 0;
    if (mover) {
      menuOpcao = (menuOpcao + 4 + mover) % 4;
      strlcpy(evento, "OK usa MENU sai", sizeof(evento));
    }
    else if (ok && menuOpcao < 3) usarItem(menuOpcao, evento, sizeof(evento));
    else if (botao == B_MENU || botao == B_VOLTAR || ok) { menuAberto = false; strlcpy(evento, salas[salaAtual].texto, sizeof(evento)); }
    return;
  }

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
      menuAberto = true;
      menuOpcao = 0;
      strlcpy(evento, "OK usa MENU sai", sizeof(evento));
      break;
    case B_VOLTAR:
      if (acao == SEGUROU) {
        recomecar();
        strlcpy(evento, "Novo jogo", sizeof(evento));
      }
      break;
  }
}

void mostrarInfo() {
  Serial.printf("[INFO] sinal %d dBm · sala %d · saida %d · mapa %s · pedal %s · botoes %lu · toque %d · memoria %u\n",
                sinalDbm, salaAtual, saidaEscolhida, mapaDoSd ? "SD" : "embutido", pedalConectado ? "OK" : "sem sinal",
                (unsigned long)botoesRecebidos, digitalRead(BOTAO_TOQUE), (unsigned)ESP.getFreeHeap());
}

// chama um monstro pelo teclado, para treinar: não gasta vida nem dá XP
void treinar(uint8_t qual) {
  comecarLuta(qual, qual / 4 + 1);
  treino = true;
}

bool lerTeclado() {
  bool usou = false;
  static uint8_t daVez = 0;
  peloTeclado = true;
  while (Serial.available()) {
    char c = Serial.read();
    usou = true;
    if (c == 'w')      usarBotao(B_CIMA, CLIQUE, 0);
    else if (c == 's') usarBotao(B_BAIXO, CLIQUE, 0);
    else if (c == 'e') usarBotao(B_OK, CLIQUE, 0);
    else if (c == 'm') usarBotao(B_MENU, CLIQUE, 0);
    else if (c == 'v') usarBotao(B_VOLTAR, CLIQUE, 0);
    else if (c == 'r') { if (lutando()) sairDaLuta(LUTA_FUGIU); usarBotao(B_VOLTAR, SEGUROU, 0); }
    else if (c == 'a') usarBotao(B_ENC_GIRO, CLIQUE, -1);
    else if (c == 'd') usarBotao(B_ENC_GIRO, CLIQUE, 1);
    else if (c == 'l' && !lutando() && !trocando) treinar(COMUM_DA_AREA(area, random(0, 3)));
    else if (c == 'c' && !lutando() && !trocando) treinar(CHEFE_DA_AREA(area));
    else if (c == 'n' && !lutando() && !trocando) { treinar(daVez); daVez = (daVez + 1) % 20; }
    else if (c == 'p' && !lutando() && !trocando) irParaArea(area % QTD_AREAS + 1);
    else {
      usou = false;
      if (c == 'i') mostrarInfo();
      if (c == '+' && volumeMusica < 10) { volumeMusica++; enviarVolume(); }
      if (c == '-' && volumeMusica > 0)  { volumeMusica--; enviarVolume(); }
    }
  }
  peloTeclado = false;
  return usou;
}

void loop() {
  uint32_t agora = millis();
  bool mudou = false;

  cuidarDoSom();
  cuidarDoCartao();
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
    if (m.tipo == MSG_GOLPE) {
      static uint32_t ultimoGolpe = 0;
      if (m.contador == ultimoGolpe) continue;
      ultimoGolpe = m.contador;
      botoesRecebidos++;
      golpeDoPedal((uint32_t)m.umidade, m.temperatura);
      continue;
    }
    if (m.tipo == MSG_PROVA) {
      espelhoDoPedal(m);
      continue;
    }
    if (m.tipo == MSG_CLIMA) {
      if (clima.ler(m.temperatura, m.umidade)) {
        Serial.printf("[CLIMA] %.1f C, %.0f%%: %s\n", clima.temperatura, clima.umidade, clima.nome());
        avisar(clima.aviso(), 2500);
        if (lutando()) luta.molhado = clima.molhado();
      }
      mudou = true;
      continue;
    }
    if (m.tipo == MSG_LUZ) {
      if ((m.acao ^ marcasLuz) & LUZ_ESCURO) {
        mudou = true;
        Serial.printf("[LUZ] Quarto %s (%d%%)\n", m.acao & LUZ_ESCURO ? "escuro" : "claro", m.giro);
      }
      marcasLuz = m.acao;
      luzQuando = millis();
      continue;
    }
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
  if (lcdRepetir || agora - ultimoLcd >= 1000) { ultimoLcd = agora; lcdRepetir = false; enviarLcd(); }
  // usa millis() de novo: o rádio pode ter recebido algo depois do "agora" lá de cima
  uint32_t contato = ultimoContatoE;
  bool conectado = contato && (millis() - contato < 3000);
  if (conectado != pedalConectado) {
    pedalConectado = conectado;
    Serial.println(conectado ? "== Placa E CONECTADA ==" : "== Placa E SEM SINAL ==");
    mudou = true;                           // manda o LCD atual e atualiza a linha do PEDAL na tela
  }

  if (avisoAte && millis() > avisoAte) {             // o aviso venceu: volta o texto da sala
    avisoAte = 0;
    enviarLcd();
  }

  if (lutando()) {
    andarLuta();
    // o OLED do PEDAL recebe a cena de novo de vez em quando, para o caso de uma mensagem se perder
    static uint32_t ultimoOled = 0;
    if (lutando() && agora - ultimoOled >= 250) { ultimoOled = agora; enviarOled(); }
  }
  static bool lutavaAntes = false;
  if (lutando() != lutavaAntes) {                    // a luta começou ou acabou: troca as duas telas
    lutavaAntes = lutando();
    pequena.fillScreen(TFT_BLACK);
    luta.painelMudou = true;
    mudou = true;
  }
  if (lutando()) {
    desenharLuta();
    if (luta.statusMudou && !momentoPreciso()) { luta.statusMudou = false; desenharStatus(); }
    return;
  }

  if (trocando) {
    desenharTroca();
    return;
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
