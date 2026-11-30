// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 5 · CALIBRAR AS DUAS TELAS (as duas no SPI2: SCL 18 · SDA 17 · ROTAÇÃO 'O')
// O SD fica sozinho no SPI3 (15/16/13/14), por isso as telas dividem o SPI2.
// Ferramentas: ESP32S3 Dev Module · PSRAM: OPI PSRAM · USB CDC On Boot: Enabled
// ============================================================================

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// Tela 2.0" (ST7789 - SPI2_HOST)
#define T20_SCL    18
#define T20_SDA    17
#define T20_CS     10
#define T20_DC      9
#define T20_RST     8

// Tela 0.96" (ST7735S - mesmo SPI2 da 2.0", CS próprio)
#define T09_SCL    18
#define T09_SDA    17
#define T09_CS      6
#define T09_DC      5
#define T09_RST     4

#define USAR_TELA_PEQUENA 1
#define SD_CS      14

// Valores calibrados Tela 2.0"
bool grdInvert = true, grdRgb = false;
int rotacao = 0;
const uint32_t FREQS[] = {16000000, 27000000, 10000000};
int idxFreq = 0;

// Valores iniciais Tela 0.96"
int  peqOffX = 24, peqOffY = 2;          // calibrado em 30/11
bool peqInvert = false, peqRgb = false;
int  peqRot = 3; // 1 = deitada (160x80), 0/2 = em pé (80x160), 3 = deitada invertida

class TelaGrande : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  TelaGrande() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0;
      c.freq_write = FREQS[idxFreq]; c.freq_read = 10000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = T20_SCL; c.pin_mosi = T20_SDA; c.pin_miso = -1; c.pin_dc = T20_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T20_CS; c.pin_rst = T20_RST; c.pin_busy = -1;
      c.panel_width = 240; c.panel_height = 320;
      c.offset_x = 0; c.offset_y = 0;
      c.readable = false; c.bus_shared = true;
      c.invert = grdInvert; c.rgb_order = grdRgb;
      _panel.config(c); }
    setPanel(&_panel);
  }
  void aplicarAjustes(bool reiniciar = false) {
    auto b = _bus.config();
    b.freq_write = FREQS[idxFreq];
    _bus.config(b);

    auto c = _panel.config();
    c.invert = grdInvert;
    c.rgb_order = grdRgb;
    _panel.config(c);

    if (reiniciar) init();
    setRotation(rotacao);
  }
};

TelaGrande grande;

#if USAR_TELA_PEQUENA
class TelaPequena : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel;
  lgfx::Bus_SPI       _bus;
public:
  TelaPequena() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0;
      c.freq_write = 16000000; c.freq_read = 10000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = T09_SCL; c.pin_mosi = T09_SDA; c.pin_miso = -1; c.pin_dc = T09_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T09_CS; c.pin_rst = T09_RST; c.pin_busy = -1;
      c.panel_width = 80; c.panel_height = 160;
      c.memory_width = 132; c.memory_height = 162;
      c.offset_x = peqOffX; c.offset_y = peqOffY;
      c.readable = false; c.bus_shared = true;
      c.invert = peqInvert; c.rgb_order = peqRgb;
      _panel.config(c); }
    setPanel(&_panel);
  }
  void aplicarAjustes(bool reiniciar = false) {
    auto c = _panel.config();
    c.offset_x = peqOffX;
    c.offset_y = peqOffY;
    c.invert = peqInvert;
    c.rgb_order = peqRgb;
    _panel.config(c);

    if (reiniciar) {
      init();
    } else {
      startWrite();
      writeCommand(peqInvert ? 0x21 : 0x20);
      endWrite();
    }
    setRotation(peqRot);
  }
};

TelaPequena pequena;

void desenharPequena(bool reiniciar = false) {
  pequena.aplicarAjustes(reiniciar);
  int W = pequena.width(), H = pequena.height();
  pequena.fillScreen(TFT_BLACK);
  pequena.drawRect(0, 0, W, H, TFT_WHITE);
  pequena.fillRect(0, 0, 6, 6, TFT_WHITE);
  pequena.fillRect(W - 6, 0, 6, 6, TFT_WHITE);
  pequena.fillRect(0, H - 6, 6, 6, TFT_WHITE);
  pequena.fillRect(W - 6, H - 6, 6, 6, TFT_WHITE);

  int bw = (W - 24) / 3;
  int bh = H / 3;
  pequena.fillRect(8, 10, bw, bh, TFT_RED);
  pequena.fillRect(12 + bw, 10, bw, bh, TFT_GREEN);
  pequena.fillRect(16 + 2 * bw, 10, bw, bh, TFT_BLUE);

  pequena.setFont(&fonts::Font0);
  pequena.setTextColor(TFT_WHITE);
  pequena.setTextDatum(top_center);
  pequena.drawString("R", 8 + bw / 2, 12 + bh);
  pequena.drawString("G", 12 + bw + bw / 2, 12 + bh);
  pequena.drawString("B", 16 + 2 * bw + bw / 2, 12 + bh);

  char linha[36];
  snprintf(linha, sizeof(linha), "x%d y%d r%d %s", peqOffX, peqOffY, peqRot, peqInvert ? "inv" : "nor");
  pequena.drawString(linha, W / 2, H - 16);
}
#endif

LGFX_Sprite cena(&grande);
#define LINHAS_BLOCO 16
uint16_t bloco[320 * LINHAS_BLOCO];

void desenharTeste(bool reiniciar = false) {
  grande.aplicarAjustes(reiniciar);
  int W = grande.width(), H = grande.height();
  grande.fillScreen(TFT_BLACK);
  grande.drawRect(0, 0, W, H, TFT_WHITE);
  grande.fillRect(0, 0, 8, 8, TFT_WHITE);
  grande.fillRect(W - 8, 0, 8, 8, TFT_WHITE);
  grande.fillRect(0, H - 8, 8, 8, TFT_WHITE);
  grande.fillRect(W - 8, H - 8, 8, 8, TFT_WHITE);

  grande.setFont(&fonts::Font2);
  grande.setTextDatum(top_center);
  grande.setTextColor(TFT_LIGHTGREY);
  grande.drawString("Teste 5 - tela 2.0", W / 2, 12);

  int bw = (W - 48) / 3, by = 36, bh = H / 3;
  grande.fillRect(16, by, bw, bh, TFT_RED);
  grande.fillRect(24 + bw, by, bw, bh, TFT_GREEN);
  grande.fillRect(32 + 2 * bw, by, bw, bh, TFT_BLUE);
  grande.setTextColor(TFT_WHITE);
  grande.drawString("VERMELHO", 16 + bw / 2, by + bh + 4);
  grande.drawString("VERDE", 24 + bw + bw / 2, by + bh + 4);
  grande.drawString("AZUL", 32 + 2 * bw + bw / 2, by + bh + 4);

  int gy = by + bh + 26, gw = W - 32;
  for (int x = 0; x < gw; x++) {
    uint8_t v = (uint8_t)(x * 255 / (gw - 1));
    grande.drawFastVLine(16 + x, gy, 16, grande.color888(v, v, v));
  }

  grande.setTextColor(0xFC60);
  grande.drawString("laranja MIXTAPE", W / 2, gy + 24);
  grande.setTextColor(TFT_LIGHTGREY);
  char linha[48];
  snprintf(linha, sizeof(linha), "%s %s  rot %d  SPI %lu MHz", grdInvert ? "inv" : "normal",
           grdRgb ? "RGB" : "BGR", rotacao, (unsigned long)(FREQS[idxFreq] / 1000000));
  grande.drawString(linha, W / 2, gy + 44);
}
// ---------- cena do game over ----------

bool prepararCena() {
  int W = grande.width(), H = grande.height();
  if (cena.width() == W && cena.height() == H) return true;
  cena.deleteSprite();
  cena.setColorDepth(16);
  cena.setPsram(true);
  if (!cena.createSprite(W, H)) {
    cena.setPsram(false);
    if (!cena.createSprite(W, H)) {
      Serial.println("ERRO: sem memoria para a cena. Ative OPI PSRAM em Ferramentas.");
      return false;
    }
    Serial.println("Aviso: cena na RAM interna (PSRAM desligada?)");
  }
  return true;
}

void desenharCenaGameOver() {
  int W = cena.width(), H = cena.height();
  cena.fillScreen(TFT_BLACK);
  for (int i = 0; i < 24; i++) {
    uint8_t r = 120 - i * 5;
    cena.drawRect(i, i, W - 2 * i, H - 2 * i, cena.color888(r, 0, 0));
  }
  cena.setTextDatum(middle_center);
  cena.setFont(&fonts::Font4);
  cena.setTextSize(1.6);
  cena.setTextColor(TFT_RED);
  cena.drawString("GAME", W / 2, H / 2 - 40);
  cena.drawString("OVER", W / 2, H / 2 + 4);
  cena.setTextSize(1);
  cena.setFont(&fonts::Font2);
  cena.setTextColor(TFT_LIGHTGREY);
  cena.drawString("o ruido venceu", W / 2, H / 2 + 50);
  cena.setTextColor(0xFC60);
  cena.drawString("MIXTAPE", W / 2, H - 40);
  int fw = (W - 64) / 3;
  cena.fillRect(32, 40, fw, 10, TFT_RED);
  cena.fillRect(32 + fw, 40, fw, 10, TFT_GREEN);
  cena.fillRect(32 + 2 * fw, 40, fw, 10, TFT_BLUE);
}

static inline uint16_t escurecer(uint16_t bruto, uint16_t fator) {
  uint16_t p = __builtin_bswap16(bruto);
  uint16_t r = ((p >> 11) * fator) >> 8;
  uint16_t g = (((p >> 5) & 0x3F) * fator) >> 8;
  uint16_t b = ((p & 0x1F) * fator) >> 8;
  return __builtin_bswap16((r << 11) | (g << 5) | b);
}

void enviarCenaComFator(uint16_t fator) {
  int W = cena.width(), H = cena.height();
  uint16_t *orig = (uint16_t *)cena.getBuffer();
  grande.startWrite();
  for (int y0 = 0; y0 < H; y0 += LINHAS_BLOCO) {
    int linhas = min(LINHAS_BLOCO, H - y0);
    int n = W * linhas;
    uint16_t *src = orig + y0 * W;
    for (int i = 0; i < n; i++) bloco[i] = escurecer(src[i], fator);
    grande.pushImage(0, y0, W, linhas, (lgfx::swap565_t *)bloco);
  }
  grande.endWrite();
}

void fadeGameOver(bool escurecendo) {
  if (!prepararCena()) return;
  desenharCenaGameOver();
  const int PASSOS = 32;
  uint32_t t0 = millis();
  if (escurecendo) {
    cena.pushSprite(0, 0);
    delay(800);
    for (int s = PASSOS; s >= 0; s--) enviarCenaComFator(s * 256 / PASSOS);
  } else {
    grande.fillScreen(TFT_BLACK);
    delay(300);
    for (int s = 0; s <= PASSOS; s++) enviarCenaComFator(s * 256 / PASSOS);
  }
  uint32_t ms = millis() - t0;
  Serial.printf("Fade %s: %d passos em %lu ms (%.1f quadros/s)\n",
                escurecendo ? "escurecendo" : "clareando", PASSOS + 1,
                (unsigned long)ms, (PASSOS + 1) * 1000.0 / ms);
}

void dissolveRuido() {
  if (!prepararCena()) return;
  desenharCenaGameOver();
  cena.pushSprite(0, 0);
  delay(800);
  int W = cena.width(), H = cena.height();
  uint16_t *buf = (uint16_t *)cena.getBuffer();
  const int PASSOS = 24;
  uint32_t t0 = millis();
  uint32_t semente = esp_random() | 1;
  for (int s = 1; s <= PASSOS; s++) {
    for (int i = 0; i < W * H; i++) {
      if (buf[i] == 0) continue;
      semente ^= semente << 13; semente ^= semente >> 17; semente ^= semente << 5;
      uint32_t r = semente;
      if ((r & 0xFF) < (uint32_t)(s * 256 / PASSOS)) {
        if ((r >> 8) & 1) {
          uint8_t v = (r >> 16) & 0xFF;
          buf[i] = __builtin_bswap16(grande.color565(v, v, v));
        } else {
          buf[i] = 0;
        }
      }
    }
    cena.pushSprite(0, 0);
  }
  cena.fillScreen(TFT_BLACK);
  cena.pushSprite(0, 0);
  uint32_t ms = millis() - t0;
  Serial.printf("Dissolve de ruido: %d quadros em %lu ms\n", PASSOS + 1, (unsigned long)ms);
}

// ---------- outros testes ----------

void testeVelocidade() {
  const int N = 20;
  const uint16_t cores[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_BLACK};
  uint32_t t0 = millis();
  for (int i = 0; i < N; i++) grande.fillScreen(cores[i % 4]);
  uint32_t ms = millis() - t0;
  Serial.printf("Velocidade: %d quadros cheios em %lu ms = %.1f quadros/s (SPI %lu MHz)\n",
                N, (unsigned long)ms, N * 1000.0 / ms, (unsigned long)(FREQS[idxFreq] / 1000000));
  desenharTeste(false);
}

void mostrarValores() {
  Serial.println();
  Serial.println("===== COLE NOS OUTROS TESTES =====");
  Serial.println("Tela 2.0\" (TelaGrande - SPI2 18/17, dividido):");
  Serial.printf ("  c.invert = %s;\n  c.rgb_order = %s;\n", grdInvert ? "true" : "false", grdRgb ? "true" : "false");
  Serial.printf ("  c.freq_write = %lu;   // SPI\n", (unsigned long)FREQS[idxFreq]);
  Serial.printf ("  setRotation(%d);\n", rotacao);
#if USAR_TELA_PEQUENA
  Serial.println("Tela 0.96\" (TelaPequena - SPI2 18/17, dividido):");
  Serial.printf ("  c.offset_x = %d;\n  c.offset_y = %d;\n  c.invert = %s;\n  c.rgb_order = %s;\n",
                 peqOffX, peqOffY, peqInvert ? "true" : "false", peqRgb ? "true" : "false");
  Serial.printf ("  setRotation(%d);\n", peqRot);
#endif
  Serial.println("==================================");
}

void ajuda() {
  Serial.println();
  Serial.println("2.0\": I = inverter  R = RGB/BGR  o = girar  q = freq SPI  f = velocidade");
  Serial.println("Efeitos: g = fade escurecendo  G = fade clareando  n = dissolve de ruido");
  Serial.println("Geral: t = tela de teste  v = valores");
#if USAR_TELA_PEQUENA
  Serial.println("0.96\": a/d = x-/x+  w/s = y-/y+  i = inverter  r = RGB/BGR  O = girar");
  Serial.printf ("0.96\" agora: x%d y%d rot %d %s %s\n", peqOffX, peqOffY, peqRot, peqInvert ? "inv" : "normal", peqRgb ? "RGB" : "BGR");
#endif
  Serial.printf ("2.0\" agora: %s %s | rot %d | SPI %lu MHz\n", grdInvert ? "inv" : "normal",
                 grdRgb ? "RGB" : "BGR", rotacao, (unsigned long)(FREQS[idxFreq] / 1000000));
}

void setup() {
  Serial.begin(115200);
  delay(1200);
  pinMode(SD_CS, OUTPUT); digitalWrite(SD_CS, HIGH);

  grande.init();
  desenharTeste(false);

#if USAR_TELA_PEQUENA
  pequena.init();
  desenharPequena(false);
#endif

  Serial.println("\n===== TESTE 5 · FINAL · PLACA V =====");
  Serial.printf("PSRAM livre: %u KB\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024);
  ajuda();
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case 'I': grdInvert = !grdInvert; desenharTeste(true); break;
    case 'R': grdRgb = !grdRgb; desenharTeste(true); break;
    case 'o': rotacao = (rotacao + 1) % 4; desenharTeste(false); break;
    case 'q': idxFreq = (idxFreq + 1) % 3; desenharTeste(true); break;
    case 'f': testeVelocidade(); break;
    case 't': desenharTeste(false); break;
    case 'g': fadeGameOver(true); break;
    case 'G': fadeGameOver(false); break;
    case 'n': dissolveRuido(); break;
    case 'v': mostrarValores(); return;
#if USAR_TELA_PEQUENA
    case 'a': peqOffX--; desenharPequena(true); break;
    case 'd': peqOffX++; desenharPequena(true); break;
    case 'w': peqOffY--; desenharPequena(true); break;
    case 's': peqOffY++; desenharPequena(true); break;
    case 'i': peqInvert = !peqInvert; desenharPequena(false); break;
    case 'r': peqRgb = !peqRgb; desenharPequena(true); break;
    case 'O': peqRot = (peqRot + 1) % 4; desenharPequena(false); break;
#endif
    case '\n': case '\r': return;
    default: break;
  }
  ajuda();
}
