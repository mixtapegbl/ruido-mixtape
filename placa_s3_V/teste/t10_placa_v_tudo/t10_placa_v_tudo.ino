// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 10 · PLACA V COMPLETA: AS DUAS TELAS + SD + RTC RODANDO JUNTOS
//
// Por que este teste existe: a ESP32-S3 só tem DOIS controladores SPI livres.
//   SPI2 -> tela 2.0"  (fios 18/17)
//   SPI3 -> tela 0.96" (fios 12/11)  E  cartão SD (fios 15/16/13/14)
// A 0.96" e o SD têm fios separados, mas usam o MESMO controlador (SPI3 = HSPI).
// Eles revezam: cada um espera o outro terminar. Este teste confere se isso
// funciona sem corromper o SD nem travar a tela.
//
// O que ele faz, sem parar:
//   - tela 2.0": desenha uma barra andando (mede quadros por segundo)
//   - SD: lê blocos de 4 KB de /log/t10.bin e confere byte a byte
//   - tela 0.96": mostra a hora do RTC e os erros, 2 vezes por segundo
//   - Monitor Serial: resumo a cada 2 s
// Deixe rodando 2 minutos. ERROS SD tem que ficar em 0 e as duas telas
// têm que continuar atualizando.
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI · Monitor 115200
// ============================================================================

#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <SPI.h>
#include <SD.h>

// --- PINOS DA PLACA V (design.md, seção 13) ---------------------------------
#define T20_SCL    18   // tela 2.0": SPI2 só dela
#define T20_SDA    17
#define T20_CS     10
#define T20_DC      9
#define T20_RST     8
#define T09_SCL    12   // tela 0.96": fios só dela, controlador SPI3
#define T09_SDA    11
#define T09_CS      6
#define T09_DC      5
#define T09_RST     4
#define SD_SCK     15   // SD: fios só dele, controlador SPI3
#define SD_MOSI    16
#define SD_MISO    13
#define SD_CS      14
#define RTC_CLK    41
#define RTC_DAT    21
#define RTC_RST    38
#define LED_PLACA  48

SPIClass spiSD(HSPI);

class TelaGrande : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel; lgfx::Bus_SPI _bus;
public:
  TelaGrande() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0; c.freq_write = 27000000; c.freq_read = 16000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = T20_SCL; c.pin_mosi = T20_SDA; c.pin_miso = -1; c.pin_dc = T20_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T20_CS; c.pin_rst = T20_RST; c.pin_busy = -1;
      c.panel_width = 240; c.panel_height = 320; c.offset_x = 0; c.offset_y = 0;
      c.readable = false; c.invert = true; c.rgb_order = false; c.bus_shared = false;
      _panel.config(c); }
    setPanel(&_panel);
  }
};

class TelaPequena : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel; lgfx::Bus_SPI _bus;
public:
  TelaPequena() {
    { auto c = _bus.config();
      c.spi_host = SPI3_HOST; c.spi_mode = 0; c.freq_write = 16000000; c.freq_read = 10000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = T09_SCL; c.pin_mosi = T09_SDA; c.pin_miso = -1; c.pin_dc = T09_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T09_CS; c.pin_rst = T09_RST; c.pin_busy = -1;
      c.panel_width = 80; c.panel_height = 160; c.memory_width = 132; c.memory_height = 162;
      c.offset_x = 26; c.offset_y = 1;   // valores do t5 (tela nova)
      c.readable = false; c.invert = false; c.rgb_order = true;
      c.bus_shared = true;                         // reveza o SPI3 com o SD
      _panel.config(c); }
    setPanel(&_panel);
  }
};

TelaGrande grande;
TelaPequena pequena;

// --- RTC DS1302 (o mesmo do t9) ---------------------------------------------
void rtcByte(uint8_t d) {
  pinMode(RTC_DAT, OUTPUT);
  for (int i = 0; i < 8; i++) {
    digitalWrite(RTC_DAT, (d >> i) & 1); delayMicroseconds(2);
    digitalWrite(RTC_CLK, HIGH); delayMicroseconds(2); digitalWrite(RTC_CLK, LOW); delayMicroseconds(2);
  }
}
uint8_t rtcLer(uint8_t reg) {
  digitalWrite(RTC_RST, LOW); digitalWrite(RTC_CLK, LOW); delayMicroseconds(4);
  digitalWrite(RTC_RST, HIGH); delayMicroseconds(4);
  rtcByte(reg | 0x01);
  pinMode(RTC_DAT, INPUT);
  uint8_t d = 0;
  for (int i = 0; i < 8; i++) {
    if (digitalRead(RTC_DAT)) d |= (1 << i);
    digitalWrite(RTC_CLK, HIGH); delayMicroseconds(2); digitalWrite(RTC_CLK, LOW); delayMicroseconds(2);
  }
  digitalWrite(RTC_RST, LOW);
  return d;
}
uint8_t bcd(uint8_t v) { return (v >> 4) * 10 + (v & 0x0F); }

// --- ARQUIVO DE TESTE NO SD -------------------------------------------------
#define BLOCO   4096
#define BLOCOS  64                                 // 64 x 4 KB = 256 KB
const char* ARQ = "/log/t10.bin";
uint8_t buf[BLOCO];

uint8_t padrao(uint32_t bloco, uint32_t i) { return (uint8_t)(bloco * 31 + i * 7 + (i >> 8)); }

bool prepararArquivo() {
  File f = SD.open(ARQ, FILE_READ);
  bool ok = f && f.size() == (size_t)BLOCO * BLOCOS;
  if (f) f.close();
  if (ok) return true;
  Serial.println("Criando /log/t10.bin (256 KB)...");
  if (!SD.exists("/log")) SD.mkdir("/log");
  f = SD.open(ARQ, FILE_WRITE);
  if (!f) return false;
  for (uint32_t b = 0; b < BLOCOS; b++) {
    for (uint32_t i = 0; i < BLOCO; i++) buf[i] = padrao(b, i);
    if (f.write(buf, BLOCO) != BLOCO) { f.close(); return false; }
  }
  f.close();
  return true;
}

// --- CONTADORES ---------------------------------------------------------------
uint32_t quadros = 0, leituras = 0, errosSD = 0, falhasAbrir = 0, kbLidos = 0;
bool sdOk = false;
char hora[12] = "--:--:--";

bool lerUmBloco() {
  static File f;
  static uint32_t bloco = 0;
  if (!f) { f = SD.open(ARQ, FILE_READ); if (!f) { falhasAbrir++; return false; } }
  bloco = (bloco * 17 + 5) % BLOCOS;               // pula pelo arquivo, não lê em ordem
  f.seek((uint32_t)bloco * BLOCO);
  size_t n = f.read(buf, BLOCO);
  leituras++; kbLidos += n / 1024;
  if (n != BLOCO) { errosSD++; f.close(); return false; }
  for (uint32_t i = 0; i < BLOCO; i++)
    if (buf[i] != padrao(bloco, i)) { errosSD++; Serial.printf("ERRO SD: bloco %lu byte %lu\n", (unsigned long)bloco, (unsigned long)i); return false; }
  return true;
}

void desenharGrande() {
  static int x = 0;
  grande.fillRect(x, 140, 8, 40, TFT_BLACK);
  x = (x + 8) % 240;
  grande.fillRect(x, 140, 8, 40, errosSD ? TFT_RED : TFT_GREEN);
  quadros++;
}

void desenharPequena() {
  pequena.fillScreen(TFT_BLACK);
  pequena.setTextColor(TFT_WHITE, TFT_BLACK);
  pequena.setFont(&fonts::Font4);
  pequena.drawString(hora, 8, 4);
  pequena.setFont(&fonts::Font2);
  pequena.setTextColor(errosSD ? TFT_RED : TFT_GREEN, TFT_BLACK);
  pequena.drawString(sdOk ? (errosSD ? "SD: COM ERRO" : "SD: OK") : "SD: SEM CARTAO", 8, 36);
  char l[32]; snprintf(l, sizeof(l), "leituras %lu", (unsigned long)leituras);
  pequena.setTextColor(TFT_LIGHTGREY, TFT_BLACK);
  pequena.drawString(l, 8, 56);
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  rgbLedWrite(LED_PLACA, 0, 0, 40);
  Serial.println("\n===== TESTE 10 · PLACA V COMPLETA =====");

  // 1) telas primeiro, depois o SD (o SD entra no SPI3 que a 0.96" já abriu)
  grande.init(); grande.setRotation(0); grande.fillScreen(TFT_BLACK);
  grande.setTextColor(TFT_WHITE); grande.setFont(&fonts::Font4);
  grande.drawString("TESTE 10", 10, 10);
  grande.setFont(&fonts::Font2);
  grande.drawString("2.0 SPI2 | 0.96 + SD SPI3 | RTC", 10, 44);
  grande.drawString("barra andando = tela 2.0 viva", 10, 200);
  Serial.println("Tela 2.0\": OK (SPI2, 18/17)");

  pequena.init(); pequena.setRotation(1); pequena.fillScreen(TFT_BLACK);
  Serial.println("Tela 0.96\": OK (SPI3, 12/11)");

  // 2) SD
  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  const uint32_t freqs[] = { 20000000, 10000000, 4000000 };
  for (uint32_t fq : freqs) {
    if (SD.begin(SD_CS, spiSD, fq)) { sdOk = true; Serial.printf("SD: OK a %lu MHz (SPI3, 15/16/13/14)\n", (unsigned long)(fq / 1000000)); break; }
    SD.end();
  }
  if (sdOk && !prepararArquivo()) { Serial.println("SD: não consegui criar /log/t10.bin"); sdOk = false; }
  if (!sdOk) Serial.println("SD: FALHOU junto com a 0.96\" (sozinho ele passa no t0?)");

  // 3) RTC
  pinMode(RTC_CLK, OUTPUT); pinMode(RTC_RST, OUTPUT);
  digitalWrite(RTC_CLK, LOW); digitalWrite(RTC_RST, LOW);
  Serial.println("RTC: lendo (CLK 41, DAT 21, RST 38)");

  rgbLedWrite(LED_PLACA, 0, 40, 0);
  Serial.println("Rodando... deixe 2 minutos e olhe ERROS SD.\n");
}

void loop() {
  static uint32_t tTela = 0, tSD = 0, tPeq = 0, tLog = 0;
  uint32_t agora = millis();

  if (agora - tTela >= 20) { tTela = agora; desenharGrande(); }
  if (sdOk && agora - tSD >= 30) { tSD = agora; lerUmBloco(); }
  if (agora - tPeq >= 500) {
    tPeq = agora;
    uint8_t s = rtcLer(0x81), m = rtcLer(0x83), h = rtcLer(0x85);
    snprintf(hora, sizeof(hora), "%02u:%02u:%02u", bcd(h & 0x3F), bcd(m & 0x7F), bcd(s & 0x7F));
    desenharPequena();
  }
  if (agora - tLog >= 2000) {
    tLog = agora;
    Serial.printf("RTC %s | tela 2.0: %lu quadros | SD: %lu leituras (%lu KB) · ERROS SD %lu · falhas ao abrir %lu\n",
                  hora, (unsigned long)quadros, (unsigned long)leituras, (unsigned long)kbLidos,
                  (unsigned long)errosSD, (unsigned long)falhasAbrir);
    rgbLedWrite(LED_PLACA, errosSD ? 40 : 0, errosSD ? 0 : 40, 0);
  }
}
