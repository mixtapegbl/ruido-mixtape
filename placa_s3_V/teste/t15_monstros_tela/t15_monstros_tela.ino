// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 15 · AMP (Placa V): MONSTROS NA TELA 2.0", LIDOS DO CARTÃO
// Precisa só da Placa V com a tela 2.0" e o cartão. Não usa PEDAL nem CAIXA.
//
// Lê /sprites/*.spr do cartão e mostra um por um, vivo: respira, balança,
// treme quando apanha e se desfaz em estática.
//
// Botão de toque (42): próximo monstro
// Monitor Serial (115200): n próximo · g apanhar · d desfazer · i situação
// Sem apertar nada, troca sozinho a cada 8 segundos.
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI (igual ao amp.ino)
// ============================================================================

#include <SPI.h>
#include <SD.h>
SPIClass spiSD(HSPI);        // barramento SPI só do cartão SD
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// --- PINOS (os mesmos do amp.ino) -------------------------------------------
#define PINO_SCL   18
#define PINO_SDA   17
#define T20_CS     10
#define T20_DC      9
#define T20_RST     8
#define T09_CS      6
#define SD_SCK     15
#define SD_MOSI    16
#define SD_MISO    13
#define SD_CS      14
#define BOTAO_TOQUE 42
#define SPI_FREQ_TELAS 16000000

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

TelaGrande grande;
LGFX_Sprite quadro(&grande);

// --- IMAGENS DO CARTÃO ---------------------------------------------------------
// .spr = "RSPR", largura, altura e os pixels RGB565. 0xF81F é o transparente.
#define TRANSPARENTE 0xF81F
#define CENA_Y 24            // a cena ocupa 240 x 176, a partir desta linha
#define CENA_L 240
#define CENA_A 176

struct Imagem {
  uint16_t* pixels = nullptr;
  uint16_t w = 0, h = 0;
};
Imagem fundo, monstro;
uint8_t fundoAtual = 0;

bool lerImagem(const char* caminho, Imagem& img) {
  File f = SD.open(caminho, FILE_READ);
  if (!f) return false;
  uint8_t cab[8] = {0};
  f.read(cab, 8);
  uint16_t w = cab[4] | (cab[5] << 8), h = cab[6] | (cab[7] << 8);
  uint32_t bytes = (uint32_t)w * h * 2;
  if (memcmp(cab, "RSPR", 4) != 0 || w == 0 || w > 240 || h == 0 || h > 320 || f.size() != bytes + 8) {
    f.close();
    return false;
  }
  uint16_t* novo = (uint16_t*)ps_malloc(bytes);
  if (!novo) { f.close(); return false; }
  bool ok = f.read((uint8_t*)novo, bytes) == bytes;
  f.close();
  if (!ok) { free(novo); return false; }
  if (img.pixels) free(img.pixels);
  img.pixels = novo;
  img.w = w;
  img.h = h;
  return true;
}

// --- DESENHO DA CENA -------------------------------------------------------------
// luz: 0 (preto) a 32 (normal)
uint16_t escurecer(uint16_t c, uint8_t luz) {
  if (luz >= 32) return c;
  uint32_t r = ((c >> 11) * luz) >> 5, g = (((c >> 5) & 63) * luz) >> 5, b = ((c & 31) * luz) >> 5;
  return (r << 11) | (g << 5) | b;
}

uint32_t sorteio = 2463534242UL;
uint32_t sortear() {
  sorteio ^= sorteio << 13;
  sorteio ^= sorteio >> 17;
  sorteio ^= sorteio << 5;
  return sorteio;
}

// tela: memória do quadro (240 de largura) já na linha da cena
// golpe: 0 a 255, o quanto o monstro está branco e tremendo
// sumico: 0 a 255, o quanto ele já virou estática
void desenharCena(uint16_t* tela, uint32_t ms, uint8_t luz, uint8_t golpe, uint8_t sumico) {
  // o fundo
  for (int i = 0; i < CENA_L * CENA_A; i++) {
    uint16_t c = fundo.pixels ? escurecer(fundo.pixels[i], luz) : 0;
    tela[i] = __builtin_bswap16(c);
  }
  if (!monstro.pixels || sumico == 255) return;

  // respiração: ele cresce e encolhe um pouco, com o pé parado no chão
  float respira = 1.0f + 0.018f * sinf(ms * 0.0026f);
  int altura = monstro.h * respira;
  if (altura > CENA_A) altura = CENA_A;
  int topo = CENA_A - altura;
  int treme = golpe ? (int)(sortear() % 9) - 4 : 0;
  int esquerda = (CENA_L - monstro.w) / 2 + treme;

  for (int y = 0; y < altura; y++) {
    int origem = y * monstro.h / altura;
    const uint16_t* linha = monstro.pixels + origem * monstro.w;
    // a cabeça balança mais que o pé
    int balanco = (int)lroundf(sinf(ms * 0.0017f + y * 0.022f) * 2.6f * (altura - y) / altura);
    if (sumico) balanco += (int)(sortear() % (1 + sumico / 6)) - sumico / 12;
    uint16_t* destino = tela + (topo + y) * CENA_L;
    for (int x = 0; x < monstro.w; x++) {
      uint16_t c = linha[x];
      if (c == TRANSPARENTE) continue;
      int px = esquerda + balanco + x;
      if (px < 0 || px >= CENA_L) continue;
      if (sumico) {
        uint32_t s = sortear();
        if ((s & 255) < sumico) continue;
        if (((s >> 8) & 255) < sumico) c = (s >> 16) & 1 ? 0xFFFF : 0x0000;
      }
      if (golpe > 90) c = 0xFFFF;
      destino[px] = __builtin_bswap16(escurecer(c, luz));
    }
  }
}

// --- LISTA -------------------------------------------------------------------------
struct Item {
  const char* arquivo;
  const char* nome;
  uint8_t area;
};
const Item LISTA[] = {
  { "rato_fio", "RATO-FIO", 1 },
  { "operario_oco", "OPERARIO OCO", 1 },
  { "drone_solda", "DRONE DE SOLDA", 1 },
  { "esteira_mae", "ESTEIRA-MAE", 1 },
  { "sanguessuga_cobre", "SANGUESSUGA DE COBRE", 2 },
  { "crocodilo_lata", "CROCODILO DE LATA", 2 },
  { "fungo_eco", "FUNGO-ECO", 2 },
  { "boca_bueiro", "BOCA DO BUEIRO", 2 },
  { "britador", "BRITADOR (voce)", 1 }
};
const uint8_t QUANTOS = sizeof(LISTA) / sizeof(LISTA[0]);

bool sdOk = false;
uint8_t atual = 0;
uint32_t comecouEm = 0, golpeEm = 0, sumicoEm = 0;
uint32_t tempoLeitura = 0;
float quadrosPorSegundo = 0;

void escreverTextos(bool achou) {
  quadro.fillRect(0, 0, 240, CENA_Y, TFT_BLACK);
  quadro.fillRect(0, CENA_Y + CENA_A, 240, 320 - CENA_Y - CENA_A, TFT_BLACK);
  quadro.drawFastHLine(0, CENA_Y + CENA_A, 240, 0xFC60);
  quadro.setFont(&fonts::Font2);
  quadro.setTextDatum(top_left);
  quadro.setTextColor(0xFC60);
  quadro.drawString(LISTA[atual].nome, 6, 4);
  char linha[48];
  quadro.setTextColor(achou ? TFT_LIGHTGREY : TFT_RED);
  if (achou) snprintf(linha, sizeof(linha), "%d x %d, lido em %lu ms", monstro.w, monstro.h, (unsigned long)tempoLeitura);
  else       snprintf(linha, sizeof(linha), sdOk ? "falta /sprites/%s.spr" : "CARTAO NAO ABRIU", LISTA[atual].arquivo);
  quadro.drawString(linha, 6, 212);
  quadro.setTextColor(0x7BEF);
  snprintf(linha, sizeof(linha), "%d de %d", atual + 1, QUANTOS);
  quadro.drawString(linha, 6, 232);
  snprintf(linha, sizeof(linha), "flash %lu MB, PSRAM %lu MB", (unsigned long)(ESP.getFlashChipSize() >> 20),
           (unsigned long)((ESP.getPsramSize() + 500000) >> 20));
  quadro.drawString(linha, 6, 252);
  quadro.drawString("Encoste no botao: proximo", 6, 292);
  grande.clearClipRect();
  quadro.pushSprite(0, 0);
}

void mostrar(uint8_t qual) {
  atual = qual % QUANTOS;
  char caminho[48];
  uint32_t inicio = millis();
  if (fundoAtual != LISTA[atual].area) {
    snprintf(caminho, sizeof(caminho), "/sprites/fundo%d.spr", LISTA[atual].area);
    if (lerImagem(caminho, fundo)) fundoAtual = LISTA[atual].area;
  }
  snprintf(caminho, sizeof(caminho), "/sprites/%s.spr", LISTA[atual].arquivo);
  bool achou = lerImagem(caminho, monstro);
  tempoLeitura = millis() - inicio;
  Serial.printf("> %s: %s em %lu ms\n", caminho, achou ? "OK" : "NAO ACHEI", (unsigned long)tempoLeitura);
  if (!achou && monstro.pixels) { free(monstro.pixels); monstro.pixels = nullptr; }
  quadro.fillRect(0, CENA_Y, CENA_L, CENA_A, TFT_BLACK);
  escreverTextos(achou);
  comecouEm = millis();
  golpeEm = 0;
  sumicoEm = 0;
}

// Sem PSRAM não dá para guardar as imagens. Aqui a tela diz qual é o motivo.
void avisarMemoria(uint32_t psram, bool quadroOk) {
  char linha[40];
  grande.fillScreen(TFT_BLACK);
  grande.setFont(&fonts::Font2);
  grande.setTextColor(TFT_RED);
#ifdef BOARD_HAS_PSRAM
  grande.drawString("PSRAM LIGADA NA IDE,", 10, 40);
  grande.drawString("MAS A PLACA NAO ACHOU", 10, 60);
  const char* motivo = "A opcao esta certa. Me avise.";
#else
  grande.drawString("GRAVADO SEM PSRAM", 10, 40);
  const char* motivo = "Ferramentas > PSRAM > OPI";
#endif
  grande.setTextColor(TFT_WHITE);
  grande.drawString(motivo, 10, 90);
  snprintf(linha, sizeof(linha), "flash: %lu MB", (unsigned long)(ESP.getFlashChipSize() >> 20));
  grande.drawString(linha, 10, 130);
  snprintf(linha, sizeof(linha), "PSRAM: %lu KB", (unsigned long)(psram >> 10));
  grande.drawString(linha, 10, 150);
  snprintf(linha, sizeof(linha), "quadro: %s", quadroOk ? "OK" : "FALHOU");
  grande.drawString(linha, 10, 170);
  snprintf(linha, sizeof(linha), "chip: %s", ESP.getChipModel());
  grande.drawString(linha, 10, 190);
  Serial.println(motivo);
  while (true) delay(1000);
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  Serial.println("\n===== TESTE 15 · MONSTROS NA TELA =====");
  pinMode(BOTAO_TOQUE, INPUT_PULLDOWN);

  // todos os CS em HIGH antes de ligar qualquer coisa (regra do t10)
  pinMode(T20_CS, OUTPUT); digitalWrite(T20_CS, HIGH);
  pinMode(T09_CS, OUTPUT); digitalWrite(T09_CS, HIGH);
  pinMode(SD_CS, OUTPUT);  digitalWrite(SD_CS, HIGH);

  grande.init();
  grande.setRotation(0);
  quadro.setPsram(true);
  quadro.setColorDepth(16);
  uint32_t psram = ESP.getPsramSize();
  bool quadroOk = quadro.createSprite(240, 320) != nullptr;
  Serial.printf("[MEMORIA] flash %lu MB · PSRAM %lu KB · quadro %s\n", (unsigned long)(ESP.getFlashChipSize() >> 20),
                (unsigned long)(psram >> 10), quadroOk ? "OK" : "FALHOU");
  if (!quadroOk || psram == 0) avisarMemoria(psram, quadroOk);
  quadro.fillScreen(TFT_BLACK);

  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  const uint32_t freqsSD[] = { 20000000, 10000000, 4000000 };
  for (uint32_t freq : freqsSD) {
    sdOk = SD.begin(SD_CS, spiSD, freq);
    if (sdOk) break;
    SD.end();
  }
  Serial.printf("[SD] %s\n", sdOk ? "OK" : "nao montou");
  mostrar(0);
}

void loop() {
  uint32_t agora = millis();

  // botão de toque: conta uma vez por encostada
  static bool encostadoAntes = false;
  bool encostado = digitalRead(BOTAO_TOQUE) == HIGH;
  static uint32_t ultimoToque = 0;
  if (encostado && !encostadoAntes && agora - ultimoToque > 300) {
    ultimoToque = agora;
    mostrar(atual + 1);
  }
  encostadoAntes = encostado;

  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'n') mostrar(atual + 1);
    if (c == 'g') golpeEm = millis();
    if (c == 'd') sumicoEm = millis();
    if (c == 'i') Serial.printf("> %s · %.1f quadros/s · leitura %lu ms · PSRAM livre %u\n", LISTA[atual].nome,
                                quadrosPorSegundo, (unsigned long)tempoLeitura, (unsigned)ESP.getFreePsram());
  }

  // roteiro automático: aparece, respira, apanha aos 4 s, se desfaz aos 6,5 s e vem o próximo
  agora = millis();
  uint32_t passou = agora - comecouEm;
  if (passou > 4000 && golpeEm == 0) golpeEm = agora;
  if (passou > 6500 && sumicoEm == 0) sumicoEm = agora;
  if (passou > 8200) { mostrar(atual + 1); return; }

  uint8_t luz = passou < 900 ? passou * 32 / 900 : 32;
  uint8_t golpe = 0, sumico = 0;
  if (golpeEm && agora - golpeEm < 350) golpe = 255 - (agora - golpeEm) * 255 / 350;
  if (sumicoEm) sumico = agora - sumicoEm >= 1400 ? 255 : (agora - sumicoEm) * 255 / 1400;

  desenharCena((uint16_t*)quadro.getBuffer() + CENA_Y * 240, agora, luz, golpe, sumico);
  grande.setClipRect(0, CENA_Y, CENA_L, CENA_A);      // manda só a cena: fica mais rápido
  quadro.pushSprite(0, 0);
  grande.clearClipRect();

  static uint32_t quadros = 0, medidoEm = 0;
  quadros++;
  if (agora - medidoEm >= 2000) {
    quadrosPorSegundo = quadros * 1000.0f / (agora - medidoEm);
    quadros = 0;
    medidoEm = agora;
  }
}
