// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 5 · CALIBRAR E TESTAR A TELA 2.0" DA PLACA V (LovyanGFX)
// A tela 0.96" fica DESLIGADA por padrão (a antiga estragou em nov/2026;
// uma nova vai ser comprada). Com USAR_TELA_PEQUENA 0, o CS dela fica em HIGH, fora do SPI.
// Quando a nova chegar: ligue-a, mude para 1 e calibre com a/d/w/s/i/r.
// A 2.0" não tem pino BLK, então o brilho não é controlado por hardware:
// o fade do game over é feito por SOFTWARE, escurecendo as cores aos poucos.
//
// Ferramentas: ESP32S3 Dev Module · PSRAM: OPI PSRAM · USB CDC On Boot: Enabled
//
// Comandos (Monitor Serial, 115200):
//   I = liga/desliga inversão       R = troca RGB <-> BGR
//   o = gira a tela (0 a 3)         q = frequência do SPI (27 / 40 / 80 MHz; 80 passa do limite da ST7789)
//   f = teste de velocidade         t = volta para a tela de teste
//   g = GAME OVER com fade escurecendo (por software)
//   G = fade clareando (volta do preto para a cena)
//   n = GAME OVER com dissolve de ruído (pixels somem em estática)
//   v = mostra os valores prontos para colar no código
//   Só com USAR_TELA_PEQUENA 1 (tela 0.96"):
//   a / d = offset_x -1 / +1   w / s = offset_y -1 / +1   i = inversão   r = RGB/BGR
// ============================================================================

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#define PINO_SCL   12
#define PINO_SDA   11
#define PINO_MISO  13
#define T20_CS     10
#define T20_DC      9
#define T20_RST     8
#define T09_CS      6
#define T09_DC      5
#define T09_RST     4
#define USAR_TELA_PEQUENA 0   // 1 = calibrar também a 0.96" (quando a nova chegar)
#define SD_CS      14

// valores calibrados (teste anterior): invert true, BGR, 27 MHz
bool grdInvert = true, grdRgb = false;
int rotacao = 0;
const uint32_t FREQS[] = {27000000, 40000000, 80000000};
int idxFreq = 0;

class TelaGrande : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  TelaGrande() { ajustar(); setPanel(&_panel); }
  void ajustar() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0;
      c.freq_write = FREQS[idxFreq]; c.freq_read = 16000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = PINO_SCL; c.pin_mosi = PINO_SDA; c.pin_miso = PINO_MISO; c.pin_dc = T20_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T20_CS; c.pin_rst = T20_RST; c.pin_busy = -1;
      c.panel_width = 240; c.panel_height = 320;
      c.offset_x = 0; c.offset_y = 0;
      c.readable = false; c.bus_shared = true;
      c.invert = grdInvert; c.rgb_order = grdRgb;
      _panel.config(c); }
  }
};

TelaGrande grande;

#if USAR_TELA_PEQUENA
// valores iniciais da 0.96" (driver Adafruit MINI160x80). Muitas 80x160 IPS
// funcionam com offset_x 26, offset_y 1 e invert true: teste os dois.
int  peqOffX = 24, peqOffY = 0;
bool peqInvert = false, peqRgb = true;

class TelaPequena : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel;
  lgfx::Bus_SPI       _bus;
public:
  TelaPequena() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0;
      c.freq_write = 27000000; c.freq_read = 16000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = PINO_SCL; c.pin_mosi = PINO_SDA; c.pin_miso = PINO_MISO; c.pin_dc = T09_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    ajustar();
    setPanel(&_panel);
  }
  void ajustar() {
    auto c = _panel.config();
    c.pin_cs = T09_CS; c.pin_rst = T09_RST; c.pin_busy = -1;
    c.panel_width = 80; c.panel_height = 160;
    c.memory_width = 132; c.memory_height = 162;
    c.offset_x = peqOffX; c.offset_y = peqOffY;
    c.readable = false; c.bus_shared = true;
    c.invert = peqInvert; c.rgb_order = peqRgb;
    _panel.config(c);
  }
};
TelaPequena pequena;

void desenharPequena() {
  pequena.ajustar();
  pequena.init();
  pequena.setRotation(1);                          // deitada: 160x80
  pequena.fillScreen(TFT_BLACK);
  pequena.drawRect(0, 0, 160, 80, TFT_WHITE);      // moldura: tem que aparecer inteira
  pequena.fillRect(0, 0, 6, 6, TFT_WHITE);
  pequena.fillRect(154, 0, 6, 6, TFT_WHITE);
  pequena.fillRect(0, 74, 6, 6, TFT_WHITE);
  pequena.fillRect(154, 74, 6, 6, TFT_WHITE);
  pequena.fillRect(12, 10, 40, 34, TFT_RED);
  pequena.fillRect(60, 10, 40, 34, TFT_GREEN);
  pequena.fillRect(108, 10, 40, 34, TFT_BLUE);
  pequena.setFont(&fonts::Font0);
  pequena.setTextColor(TFT_WHITE);
  pequena.setTextDatum(top_center);
  pequena.drawString("VERM", 32, 48);
  pequena.drawString("VERDE", 80, 48);
  pequena.drawString("AZUL", 128, 48);
  char linha[32];
  snprintf(linha, sizeof(linha), "x%d y%d %s %s", peqOffX, peqOffY, peqInvert ? "inv" : "normal", peqRgb ? "RGB" : "BGR");
  pequena.drawString(linha, 80, 62);
}
#endif
LGFX_Sprite cena(&grande);     // a cena do game over fica guardada aqui (PSRAM)

// bloco de linhas usado para enviar a cena escurecida (RAM interna, rápida)
#define LINHAS_BLOCO 16
uint16_t bloco[320 * LINHAS_BLOCO];

// ---------- tela de teste ----------

void iniciarTela() {
  grande.ajustar();
  grande.init();
  grande.setRotation(rotacao);
}

void desenharTeste() {
  iniciarTela();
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
  if (cena.width() == W && cena.height() == H) return true;   // já existe nesse tamanho
  cena.deleteSprite();
  cena.setColorDepth(16);
  cena.setPsram(true);
  if (!cena.createSprite(W, H)) {
    cena.setPsram(false);                  // sem PSRAM: tenta na RAM interna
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
  // vinheta vermelha nas bordas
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
  // faixas de cor para ver se todas escurecem por igual
  int fw = (W - 64) / 3;
  cena.fillRect(32, 40, fw, 10, TFT_RED);
  cena.fillRect(32 + fw, 40, fw, 10, TFT_GREEN);
  cena.fillRect(32 + 2 * fw, 40, fw, 10, TFT_BLUE);
}

// escurece uma cor RGB565 guardada com os bytes trocados (como a LovyanGFX guarda)
static inline uint16_t escurecer(uint16_t bruto, uint16_t fator) {   // fator 0..256
  uint16_t p = __builtin_bswap16(bruto);
  uint16_t r = ((p >> 11) * fator) >> 8;
  uint16_t g = (((p >> 5) & 0x3F) * fator) >> 8;
  uint16_t b = ((p & 0x1F) * fator) >> 8;
  return __builtin_bswap16((r << 11) | (g << 5) | b);
}

// envia a cena inteira multiplicada por "fator" (256 = original, 0 = preto)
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
    cena.pushSprite(0, 0);          // mostra a cena inteira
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
  Serial.println("Ficou suave? Todas as cores escureceram por igual?");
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
  uint32_t semente = esp_random() | 1;                // xorshift: bem mais rápido que esp_random()
  for (int s = 1; s <= PASSOS; s++) {
    // cada pixel ainda aceso tem chance de virar estática ou apagar
    for (int i = 0; i < W * H; i++) {
      if (buf[i] == 0) continue;
      semente ^= semente << 13; semente ^= semente >> 17; semente ^= semente << 5;
      uint32_t r = semente;
      if ((r & 0xFF) < (uint32_t)(s * 256 / PASSOS)) {
        if ((r >> 8) & 1) {
          uint8_t v = (r >> 16) & 0xFF;                 // cinza aleatório = estática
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
  Serial.println("Se a imagem ficou com lixo ou cores erradas, essa frequencia e alta demais.");
  desenharTeste();
}

void mostrarValores() {
  Serial.println();
  Serial.println("===== COLE NOS OUTROS TESTES =====");
  Serial.println("Tela 2.0\" (TelaGrande):");
  Serial.printf ("  c.invert = %s;\n  c.rgb_order = %s;\n", grdInvert ? "true" : "false", grdRgb ? "true" : "false");
  Serial.printf ("  c.freq_write = %lu;   // SPI\n", (unsigned long)FREQS[idxFreq]);
  Serial.printf ("  setRotation(%d);\n", rotacao);
#if USAR_TELA_PEQUENA
  Serial.println("Tela 0.96\" (TelaPequena):");
  Serial.printf ("  c.offset_x = %d;\n  c.offset_y = %d;\n  c.invert = %s;\n  c.rgb_order = %s;\n",
                 peqOffX, peqOffY, peqInvert ? "true" : "false", peqRgb ? "true" : "false");
#endif
  Serial.println("==================================");
}

void ajuda() {
  Serial.println();
  Serial.println("I = inverter  R = RGB/BGR  o = girar  q = freq SPI  f = velocidade");
  Serial.println("g = fade escurecendo  G = fade clareando  n = dissolve de ruido");
  Serial.println("t = tela de teste  v = valores");
#if USAR_TELA_PEQUENA
  Serial.println("0.96\": a/d = x-/x+  w/s = y-/y+  i = inverter  r = RGB/BGR");
  Serial.printf ("0.96\" agora: x%d y%d %s %s\n", peqOffX, peqOffY, peqInvert ? "inv" : "normal", peqRgb ? "RGB" : "BGR");
#endif
  Serial.printf ("Agora: %s %s | rot %d | SPI %lu MHz\n", grdInvert ? "inv" : "normal",
                 grdRgb ? "RGB" : "BGR", rotacao, (unsigned long)(FREQS[idxFreq] / 1000000));
}

void setup() {
  Serial.begin(115200);
  delay(1200);
  pinMode(SD_CS, OUTPUT);  digitalWrite(SD_CS, HIGH);    // SD fora do barramento
  pinMode(T09_CS, OUTPUT); digitalWrite(T09_CS, HIGH);   // tela 0.96" fora do barramento
  desenharTeste();
#if USAR_TELA_PEQUENA
  desenharPequena();
#endif
  Serial.println("\n===== TESTE 5 · TELA 2.0\" · PLACA V =====");
  Serial.printf("PSRAM livre: %u KB\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024);
  ajuda();
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case 'I': grdInvert = !grdInvert; desenharTeste(); break;
    case 'R': grdRgb = !grdRgb; desenharTeste(); break;
    case 'o': rotacao = (rotacao + 1) % 4; desenharTeste(); break;
    case 'q': idxFreq = (idxFreq + 1) % 3; desenharTeste(); break;
    case 'f': testeVelocidade(); break;
    case 't': desenharTeste(); break;
    case 'g': fadeGameOver(true); break;
    case 'G': fadeGameOver(false); break;
    case 'n': dissolveRuido(); break;
    case 'v': mostrarValores(); return;
#if USAR_TELA_PEQUENA
    case 'a': peqOffX--; desenharPequena(); break;
    case 'd': peqOffX++; desenharPequena(); break;
    case 'w': peqOffY--; desenharPequena(); break;
    case 's': peqOffY++; desenharPequena(); break;
    case 'i': peqInvert = !peqInvert; desenharPequena(); break;
    case 'r': peqRgb = !peqRgb; desenharPequena(); break;
#endif
    case '\n': case '\r': return;
    default: break;
  }
  ajuda();
}
