// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 13 · BOTÃO DE TOQUE + FADE DA LUZ (BLK) DA TELA 0.96" · PLACA V
// Ferramentas: ESP32S3 Dev Module · PSRAM: OPI PSRAM · USB CDC On Boot: Enabled
//
// Ligação:
//   TTP223 VCC -> 3V3   ·   GND -> GND   ·   I/O -> GPIO 42
//   Tela 0.96": SCL 12 · SDA 11 · CS 6 · DC 5 · RES 4 · BLK 48
//   (o RTC continua em CLK 41 · DAT 21 · RST 38: nenhum pino em comum)
//
// Um toque: a luz da 0.96" apaga devagar até BRILHO_MIN.
// Outro toque: acende devagar até BRILHO_MAX.
// A tecla "l" no Monitor Serial faz o mesmo, para testar sem o botão.
// Não encoste no botão enquanto a placa liga: o TTP223 se calibra nesse momento.
// ============================================================================

#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// Tela 0.96" (ST7735S - SPI3_HOST)
#define T09_SCL    12
#define T09_SDA    11
#define T09_CS      6
#define T09_DC      5
#define T09_RST     4
#define T09_BLK    48   // funcionou no teste; se um dia a placa não ligar, tire o BLK daqui primeiro

#define BOTAO_PINO 42  // NÃO use 35 (PSRAM) nem 19/20 (USB do Serial)
#define SD_CS      14

// Valores do fade (os mesmos do teste da Placa V)
#define BRILHO_MAX  255
#define BRILHO_MIN   30
#define PASSO         5
#define ESPERA_MS    25

class TelaPequena : public lgfx::LGFX_Device {
  lgfx::Panel_ST7735S _panel;
  lgfx::Bus_SPI       _bus;
  lgfx::Light_PWM     _luz;
public:
  TelaPequena() {
    { auto c = _bus.config();
      c.spi_host = SPI3_HOST; c.spi_mode = 0;
      c.freq_write = 16000000; c.freq_read = 10000000;
      c.spi_3wire = false; c.use_lock = true; c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = T09_SCL; c.pin_mosi = T09_SDA; c.pin_miso = -1; c.pin_dc = T09_DC;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = T09_CS; c.pin_rst = T09_RST; c.pin_busy = -1;
      c.panel_width = 80; c.panel_height = 160;
      c.memory_width = 132; c.memory_height = 162;
      c.offset_x = 24; c.offset_y = 2;   // calibrado em 21/12 (rotação 3)
      c.readable = false; c.bus_shared = false;
      c.invert = false; c.rgb_order = true;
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

TelaPequena pequena;

int brilho = BRILHO_MAX;
bool botaoAntes = false;
int toques = 0;

void desenharFundo() {
  int W = pequena.width(), H = pequena.height();
  pequena.fillScreen(TFT_BLACK);
  pequena.drawRect(0, 0, W, H, TFT_WHITE);

  pequena.setFont(&fonts::Font0);
  pequena.setTextDatum(top_center);
  pequena.setTextColor(TFT_WHITE);
  pequena.drawString("BOTAO + FADE", W / 2, 8);
  pequena.setTextColor(TFT_LIGHTGREY);
  pequena.drawString("toque: apaga/acende", W / 2, 20);

  char linha[32];
  snprintf(linha, sizeof(linha), "BLK %d  BOTAO %d", T09_BLK, BOTAO_PINO);
  pequena.drawString(linha, W / 2, H - 12);
}

// Barra laranja que mostra o brilho atual
void desenharBarra() {
  int W = pequena.width();
  int largura = (W - 20) * brilho / 255;

  pequena.fillRect(10, 36, W - 20, 10, TFT_DARKGREY);
  pequena.fillRect(10, 36, largura, 10, 0xFC60);

  char linha[16];
  snprintf(linha, sizeof(linha), "brilho %3d", brilho);
  pequena.setTextColor(TFT_WHITE, TFT_BLACK);
  pequena.drawString(linha, W / 2, 52);
}

// Vai mudando o brilho de PASSO em PASSO até chegar no alvo
void fadeAte(int alvo) {
  int passo = (alvo > brilho) ? PASSO : -PASSO;

  while (brilho != alvo) {
    brilho += passo;
    if (passo > 0 && brilho > alvo) brilho = alvo;
    if (passo < 0 && brilho < alvo) brilho = alvo;

    pequena.setBrightness(brilho);
    desenharBarra();
    delay(ESPERA_MS);
  }
}

void trocarLuz() {
  if (brilho > BRILHO_MIN) {
    fadeAte(BRILHO_MIN);
  } else {
    fadeAte(BRILHO_MAX);
  }
  Serial.printf("Luz agora em %d\n", brilho);
}

void setup() {
  Serial.begin(115200);
  delay(1200);

  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);   // SD fora do caminho

  // pull-down: se o fio do I/O soltar, o pino fica LOW em vez de ler ruído
  pinMode(BOTAO_PINO, INPUT_PULLDOWN);

  pequena.init();
  pequena.setRotation(3);
  pequena.setBrightness(brilho);
  desenharFundo();
  desenharBarra();

  Serial.println("\n===== TESTE BOTAO + FADE DO BLK =====");
  Serial.printf("Botao: GPIO %d   BLK: GPIO %d (PWM 12 kHz)\n", BOTAO_PINO, T09_BLK);
  Serial.printf("Fade: %d ate %d, passo %d, %d ms\n", BRILHO_MAX, BRILHO_MIN, PASSO, ESPERA_MS);
  Serial.println("Encoste no botao, ou mande l no Serial.");
}

void loop() {
  bool tocando = digitalRead(BOTAO_PINO) == HIGH;   // TTP223: HIGH enquanto encosta

  if (tocando && !botaoAntes) {
    toques++;
    Serial.printf("Toque %d\n", toques);
    trocarLuz();
  }
  botaoAntes = tocando;

  if (Serial.available()) {
    if (Serial.read() == 'l') trocarLuz();
  }
}