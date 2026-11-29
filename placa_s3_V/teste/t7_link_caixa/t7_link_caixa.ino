// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 7 · PLACA V (AMP) falando com a CAIXA (DevKit V1) por FIO (UART)
// Pingue-pongue: o AMP manda "PING n" a cada 1 s e a CAIXA responde "PONG n".
// A tela 2.0" mostra conexão, tempo de ida e volta e mensagens perdidas.
// Grave junto com o placa_devkit/teste/t7_link_amp na CAIXA.
//
// LIGAÇÃO (o TX de uma vai no RX da outra):
//   AMP GPIO 39 (TX) ---> CAIXA GPIO 16 (RX2)
//   AMP GPIO 40 (RX) <--- CAIXA GPIO 17 (TX2)
//   AMP GND ------------- CAIXA GND           (obrigatório)
//
// Monitor Serial do AMP (115200): o que você digitar é repassado para a CAIXA.
//   Exemplos: S1 (efeito 1) · M1 (música 1) · X (para a música) · V5 (volume 5)
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI · USB CDC On Boot Enabled
// ============================================================================

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// --- MATRIZ DE PINOS DA PLACA V ---------------------------------------------
#define PINO_SCL   12
#define PINO_SDA   11
#define PINO_MISO  13
#define T20_CS     10
#define T20_DC      9
#define T20_RST     8
#define T09_CS      6     // tela 0.96": fica fora do SPI neste teste
#define SD_CS      14
#define LED_PLACA  48
#define UART_TX    39     // vai no RX2 (16) da CAIXA
#define UART_RX    40     // vem do TX2 (17) da CAIXA
#define UART_BAUD  115200
#define SPI_FREQ_TELAS 27000000

// --- TELA 2.0" ST7789 (valores do t5_calibrar_telas) ------------------------
class TelaGrande : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  TelaGrande() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST; c.spi_mode = 0;
      c.freq_write = SPI_FREQ_TELAS; c.freq_read = 16000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = PINO_SCL; c.pin_mosi = PINO_SDA; c.pin_miso = PINO_MISO; c.pin_dc = T20_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T20_CS; c.pin_rst = T20_RST; c.pin_busy = -1;
      c.panel_width = 240; c.panel_height = 320;
      c.offset_x = 0; c.offset_y = 0;
      c.readable = false; c.bus_shared = true;
      c.invert = true; c.rgb_order = false;          // calibrado: inv + BGR
      _panel.config(c); }
    setPanel(&_panel);
  }
};

TelaGrande  grande;
LGFX_Sprite quadro(&grande);

// --- estado do link ----------------------------------------------------------
uint32_t pingsEnviados = 0, pongsRecebidos = 0, perdidos = 0;
uint32_t ultimoPingNum = 0, ultimoPingHora = 0;
bool     esperandoPong = false;
uint32_t ultimoContato = 0;
uint32_t rttUltimo = 0, rttSoma = 0, rttMin = 0xFFFFFFFF, rttMax = 0;

char registro[8][28];
uint8_t qtdRegistro = 0;

void ledPlaca(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(LED_PLACA, r, g, b); }

void registrar(const char *txt) {
  if (qtdRegistro < 8) qtdRegistro++;
  for (int i = qtdRegistro - 1; i > 0; i--) strcpy(registro[i], registro[i - 1]);
  strncpy(registro[0], txt, 27);
  registro[0][27] = 0;
}

// --- leitura de linhas (termina em \n, ignora \r) ----------------------------
bool lerLinha(Stream &s, char *buf, size_t tam, size_t &pos) {
  while (s.available()) {
    char c = s.read();
    if (c == '\r') continue;
    if (c == '\n') { buf[pos] = 0; pos = 0; return true; }
    if (pos < tam - 1) buf[pos++] = c;
  }
  return false;
}

// --- tela ----------------------------------------------------------------------
void desenhar(bool conectado) {
  quadro.fillScreen(TFT_BLACK);
  quadro.setTextDatum(top_center);
  quadro.setFont(&fonts::Font4);
  quadro.setTextColor(0xFC60);
  quadro.drawString("RUIDO", 120, 8);
  quadro.setFont(&fonts::Font2);
  quadro.setTextColor(TFT_LIGHTGREY);
  quadro.drawString("Teste 7 - fio AMP <-> CAIXA", 120, 38);
  quadro.setTextColor(conectado ? TFT_GREEN : TFT_RED);
  quadro.drawString(conectado ? "CAIXA conectada" : "Esperando a CAIXA...", 120, 58);

  char linha[44];
  quadro.setTextColor(TFT_WHITE);
  snprintf(linha, sizeof(linha), "PING %lu  PONG %lu  perdidos %lu",
           (unsigned long)pingsEnviados, (unsigned long)pongsRecebidos, (unsigned long)perdidos);
  quadro.drawString(linha, 120, 80);
  if (pongsRecebidos) {
    snprintf(linha, sizeof(linha), "ida e volta %lu ms (%lu a %lu)",
             (unsigned long)rttUltimo, (unsigned long)rttMin, (unsigned long)rttMax);
  } else {
    snprintf(linha, sizeof(linha), "ida e volta: --");
  }
  quadro.drawString(linha, 120, 98);

  quadro.drawFastHLine(10, 120, 220, TFT_DARKGREY);
  quadro.setTextDatum(top_left);
  for (uint8_t i = 0; i < qtdRegistro; i++) {
    quadro.setTextColor(i == 0 ? TFT_WHITE : TFT_DARKGREY);
    quadro.drawString(registro[i], 12, 128 + i * 20);
  }

  quadro.setFont(&fonts::Font0);
  quadro.setTextColor(TFT_DARKGREY);
  quadro.setTextDatum(bottom_center);
  quadro.drawString("TX 39 -> RX2 16 | RX 40 <- TX2 17 | GND", 120, 314);
  quadro.pushSprite(0, 0);
}

// --- mensagens que chegam da CAIXA ---------------------------------------------
void tratarDaCaixa(const char *msg) {
  ultimoContato = millis();
  unsigned long n;
  if (sscanf(msg, "PONG %lu", &n) == 1) {
    if (esperandoPong && n == ultimoPingNum) {
      rttUltimo = millis() - ultimoPingHora;
      rttSoma += rttUltimo;
      if (rttUltimo < rttMin) rttMin = rttUltimo;
      if (rttUltimo > rttMax) rttMax = rttUltimo;
      esperandoPong = false;
      pongsRecebidos++;
    }
    return;                                    // PONG não polui o registro
  }
  char txt[28];
  snprintf(txt, sizeof(txt), "<- %s", msg);
  registrar(txt);
  Serial.printf("<- CAIXA: %s\n", msg);
}

// ----------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(1200);
  pinMode(SD_CS, OUTPUT);  digitalWrite(SD_CS, HIGH);    // SD fora do SPI
  pinMode(T09_CS, OUTPUT); digitalWrite(T09_CS, HIGH);   // tela 0.96" fora do SPI
  ledPlaca(0, 0, 40);

  grande.init();
  grande.setRotation(0);
  quadro.setColorDepth(16);
  quadro.setPsram(true);
  if (!quadro.createSprite(240, 320)) {
    quadro.setPsram(false);
    quadro.createSprite(240, 320);
    Serial.println("Aviso: sprite na RAM interna (ative OPI PSRAM em Ferramentas)");
  }

  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);
  Serial.println("\n===== TESTE 7 · AMP <-> CAIXA POR FIO =====");
  Serial.printf("UART: TX %d -> RX2 16 da CAIXA | RX %d <- TX2 17 da CAIXA | %d baud\n",
                UART_TX, UART_RX, UART_BAUD);
  Serial.println("Digite um comando para repassar a CAIXA (ex.: S1, M1, X, V5).");

  registrar("UART iniciada");
  desenhar(false);
  ledPlaca(40, 0, 0);
}

void loop() {
  uint32_t agora = millis();
  bool mudou = false;

  // 1. o que chega da CAIXA
  static char bufCaixa[64]; static size_t posCaixa = 0;
  while (lerLinha(Serial1, bufCaixa, sizeof(bufCaixa), posCaixa)) {
    if (bufCaixa[0]) { tratarDaCaixa(bufCaixa); mudou = true; }
  }

  // 2. o que você digita no Monitor vai para a CAIXA
  static char bufUsb[64]; static size_t posUsb = 0;
  while (lerLinha(Serial, bufUsb, sizeof(bufUsb), posUsb)) {
    if (!bufUsb[0]) continue;
    Serial1.println(bufUsb);
    char txt[28];
    snprintf(txt, sizeof(txt), "-> %s", bufUsb);
    registrar(txt);
    Serial.printf("-> CAIXA: %s\n", bufUsb);
    mudou = true;
  }

  // 3. PING a cada 1 s (um PING sem PONG em 1 s conta como perdido)
  static uint32_t ultimoEnvio = 0;
  if (agora - ultimoEnvio >= 1000) {
    ultimoEnvio = agora;
    if (esperandoPong) { perdidos++; mudou = true; Serial.printf("PING %lu sem resposta\n", (unsigned long)ultimoPingNum); }
    ultimoPingNum = ++pingsEnviados;
    ultimoPingHora = agora;
    esperandoPong = true;
    Serial1.printf("PING %lu\n", (unsigned long)ultimoPingNum);
    // sem redesenhar aqui: desenhar leva ~45 ms e entraria no tempo de ida e volta.
    // A tela atualiza quando o PONG chegar.
  }

  // 4. conexão: alguma resposta nos últimos 3 s
  static bool conectadoAntes = false;
  bool conectado = ultimoContato && (agora - ultimoContato < 3000);
  if (conectado != conectadoAntes) {
    conectadoAntes = conectado;
    ledPlaca(conectado ? 0 : 40, conectado ? 40 : 0, 0);
    registrar(conectado ? "CAIXA conectou" : "CAIXA sumiu");
    Serial.println(conectado ? "== CAIXA CONECTADA ==" : "== CAIXA SEM RESPOSTA ==");
    mudou = true;
  }

  // 5. resumo no Monitor a cada 10 s
  static uint32_t ultimoResumo = 0;
  if (agora - ultimoResumo >= 10000 && pingsEnviados) {
    ultimoResumo = agora;
    Serial.printf("Resumo: %lu PING · %lu PONG · %lu perdidos · ida e volta media %lu ms\n",
                  (unsigned long)pingsEnviados, (unsigned long)pongsRecebidos, (unsigned long)perdidos,
                  pongsRecebidos ? (unsigned long)(rttSoma / pongsRecebidos) : 0UL);
  }

  if (mudou) desenhar(conectado);
}
