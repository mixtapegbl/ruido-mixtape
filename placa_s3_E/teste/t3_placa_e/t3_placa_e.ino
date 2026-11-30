// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE FINAL t3_placa_e · TUDO INTEGRADO (LCD + OLED + BOTÕES + EC11 + DHT11 + BUZZER + RGB)
// Placa E: ESP32S3 Dev Module · LED RGB: Cátodo Comum (GND)
// ============================================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// Telas I2C
#define I2C_SDA     8
#define I2C_SCL     9
#define LCD_ADDR    0x27
#define OLED_ADDR   0x3C

// Botões (GND comum)
#define BTN_MENU    1
#define BTN_CIMA    2
#define BTN_BAIXO   4
#define BTN_OK      5
#define BTN_VOLTAR  6

// Encoder EC11 (GND comum)
#define ENC_A       10
#define ENC_B       11
#define ENC_BTN     12

// DHT11, Buzzer e LED RGB (Cátodo Comum - GND)
#define DHT_PIN     7
#define DHT_TYPE    DHT11
#define BUZZER_PIN  13
#define RGB_R       14
#define RGB_G       21
#define RGB_B       47

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
DHT dht(DHT_PIN, DHT_TYPE);

volatile int32_t posEncoder = 0;
volatile uint8_t estadoAnterior = 0;

String ultimoEvento = "PLACA E OK!";
uint32_t totalCliques = 0;
float tempAtual = 0.0;
float umidAtual = 0.0;

// LED RGB Cátodo Comum (1 = acende, 0 = apaga)
void setRGB(bool r, bool g, bool b) {
  digitalWrite(RGB_R, r ? HIGH : LOW);
  digitalWrite(RGB_G, g ? HIGH : LOW);
  digitalWrite(RGB_B, b ? HIGH : LOW);
}

// Bipe rápido no Buzzer (usando tone nativo do ESP32)
void bip(uint16_t freq, uint16_t duracaoMs) {
  tone(BUZZER_PIN, freq, duracaoMs);
}

void IRAM_ATTR lerEncoderISR() {
  uint8_t a = digitalRead(ENC_A);
  uint8_t b = digitalRead(ENC_B);
  uint8_t atual = (a << 1) | b;
  uint8_t transicao = (estadoAnterior << 2) | atual;

  if (transicao == 0b1101 || transicao == 0b0100 || transicao == 0b0010 || transicao == 0b1011) {
    posEncoder++;
  } else if (transicao == 0b1110 || transicao == 0b0111 || transicao == 0b0001 || transicao == 0b1000) {
    posEncoder--;
  }
  estadoAnterior = atual;
}

void atualizarTelas(int32_t passos) {
  // 1. LCD 16x2: Linha 1 = Evento | Linha 2 = Encoder + Temperatura/Umidade
  lcd.setCursor(0, 0);
  lcd.printf("%-16s", ultimoEvento.c_str());

  lcd.setCursor(0, 1);
  if (isnan(tempAtual) || isnan(umidAtual)) {
    lcd.printf("E:%-4ld DHT:ERRO ", (long)passos);
  } else {
    lcd.printf("E:%-3ld %2.0fC %2.0f%%  ", (long)passos, tempAtual, umidAtual);
  }

  // 2. OLED 0.96": Painel completo com tudo
  oled.clearDisplay();
  oled.drawRect(0, 0, 128, 64, SSD1306_WHITE);

  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(5, 4);
  oled.println("RUIDO - PLACA E");   // a fonte do OLED não tem acento
  oled.drawFastHLine(0, 14, 128, SSD1306_WHITE);

  oled.setCursor(5, 18);
  oled.println(ultimoEvento);

  oled.setCursor(5, 31);
  oled.printf("ENC:%ld  CLQ:%lu", (long)passos, (unsigned long)totalCliques);

  oled.setCursor(5, 46);
  if (isnan(tempAtual) || isnan(umidAtual)) {
    oled.println("DHT11: Sem leitura");
  } else {
    oled.printf("T:%.1fC  U:%.0f%%", tempAtual, umidAtual);
  }

  oled.display();
}


bool verificarBotao(uint8_t pino, const char* nome, bool &estavel, bool &ultima, uint32_t &tempo,
                    bool r, bool g, bool b, uint16_t freqBip) {
  bool leitura = digitalRead(pino);
  if (leitura != ultima) {
    tempo = millis();
  }
  ultima = leitura;

  if ((millis() - tempo) > 25) {
    if (leitura != estavel) {
      estavel = leitura;
      if (estavel == LOW) {
        ultimoEvento = nome;
        totalCliques++;
        setRGB(r, g, b);
        bip(freqBip, 35);
        Serial.printf("[BTN] %s (GPIO %d) | Cliques: %lu\n", nome, pino, (unsigned long)totalCliques);
        return true;
      }
    }
  }
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Configura LED RGB e Buzzer
  pinMode(RGB_R, OUTPUT);
  pinMode(RGB_G, OUTPUT);
  pinMode(RGB_B, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setRGB(0, 0, 0);

  // Configura Botões e Encoder
  pinMode(BTN_MENU,   INPUT_PULLUP);
  pinMode(BTN_CIMA,   INPUT_PULLUP);
  pinMode(BTN_BAIXO,  INPUT_PULLUP);
  pinMode(BTN_OK,     INPUT_PULLUP);
  pinMode(BTN_VOLTAR, INPUT_PULLUP);
  pinMode(ENC_BTN,    INPUT_PULLUP);

  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  estadoAnterior = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  attachInterrupt(digitalPinToInterrupt(ENC_A), lerEncoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), lerEncoderISR, CHANGE);

  // Inicia I2C, Telas e DHT11
  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("ERRO: OLED 0x3C nao encontrado!");
  }

  dht.begin();

  // Teste rápido visual e sonoro no boot (R -> G -> B + bipe)
  Serial.println("\n===== TESTE FINAL t3_placa_e =====");
  setRGB(1, 0, 0); bip(800, 60);  delay(200);
  setRGB(0, 1, 0); bip(1000, 60); delay(200);
  setRGB(0, 0, 1); bip(1200, 60); delay(200);
  setRGB(0, 1, 0); // Fica verde indicando pronto

  // Primeira leitura do DHT11
  tempAtual = dht.readTemperature();
  umidAtual = dht.readHumidity();
  atualizarTelas(0);
}

void loop() {
  static int32_t ultimoDetent = 0;
  static uint32_t ultimoDHT = 0;

  static bool estMenu = true, ultMenu = true;       static uint32_t tMenu = 0;
  static bool estCima = true, ultCima = true;       static uint32_t tCima = 0;
  static bool estBaixo = true, ultBaixo = true;     static uint32_t tBaixo = 0;
  static bool estOk = true, ultOk = true;           static uint32_t tOk = 0;
  static bool estVoltar = true, ultVoltar = true;   static uint32_t tVoltar = 0;
  static bool estEncBtn = true, ultEncBtn = true;   static uint32_t tEncBtn = 0;

  bool mudou = false;

  // 1. Giro do Encoder EC11
  int32_t detentAtual = posEncoder / 4;
  if (detentAtual != ultimoDetent) {
    if (detentAtual > ultimoDetent) {
      ultimoEvento = "ENC: HORARIO +";
      setRGB(0, 1, 1); // Ciano
      bip(1400, 15);
    } else {
      ultimoEvento = "ENC: ANTI-HOR -";
      setRGB(1, 0, 1); // Magenta
      bip(1100, 15);
    }
    ultimoDetent = detentAtual;
    Serial.printf("[ENC] %ld (%s)\n", (long)detentAtual, ultimoEvento.c_str());
    mudou = true;
  }

  // 2. Botões (cada um acende uma cor e toca um tom diferente)
  if (verificarBotao(BTN_MENU,   "BTN: MENU",    estMenu,   ultMenu,   tMenu,   1, 1, 0, 900))  mudou = true; // Amarelo
  if (verificarBotao(BTN_CIMA,   "BTN: CIMA",    estCima,   ultCima,   tCima,   0, 0, 1, 1100)) mudou = true; // Azul
  if (verificarBotao(BTN_BAIXO,  "BTN: BAIXO",   estBaixo,  ultBaixo,  tBaixo,  0, 1, 1, 800))  mudou = true; // Ciano
  if (verificarBotao(BTN_OK,     "BTN: OK",      estOk,     ultOk,     tOk,     0, 1, 0, 1500)) mudou = true; // Verde
  if (verificarBotao(BTN_VOLTAR, "BTN: VOLTAR",  estVoltar, ultVoltar, tVoltar, 1, 0, 0, 600))  mudou = true; // Vermelho
  if (verificarBotao(ENC_BTN,    "ENC: CLICK",   estEncBtn, ultEncBtn, tEncBtn, 1, 1, 1, 1800)) mudou = true; // Branco

  // 3. Leitura do DHT11 a cada 2,5 segundos (tempo mínimo de atualização do sensor)
  if (millis() - ultimoDHT >= 2500) {
    ultimoDHT = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      tempAtual = t;
      umidAtual = h;
      Serial.printf("[DHT11] Temp: %.1f C | Umid: %.0f%%\n", tempAtual, umidAtual);
      mudou = true;
    }
  }

  if (mudou) {
    atualizarTelas(ultimoDetent);
  }
}
