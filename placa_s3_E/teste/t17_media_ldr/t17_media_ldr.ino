// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// Placa E (PEDAL) — Código Completo Integrado
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI
// Bibliotecas necessárias:
//   - Wire.h (nativa)
//   - LiquidCrystal_I2C (Frank de Brabander)
//   - Adafruit GFX Library + Adafruit SSD1306
//   - DHT sensor library (Adafruit)
//   - Preferences.h (nativa - salva calibração na memória flash)
// ============================================================================

#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Preferences.h>

// ============================================================================
// MAPEAMENTO COMPLETO DE PINOS (PLACA E - PEDAL)
// ============================================================================

// I2C Compartilhado (LCD 16x2 + OLED 0.96")
#define I2C_SDA 8
#define I2C_SCL 9

// Sensores
#define PINO_LDR_QUARTO 7
#define PINO_LDR_MAO    3
#define PINO_DHT_NOVO   15
#define PINO_DHT_ANTIGO 7  // Usado enquanto os LDRs não forem calibrados

// Botões (INPUT_PULLUP -> acionam em LOW)
#define BTN_MENU   1
#define BTN_CIMA   2
#define BTN_BAIXO  4
#define BTN_OK     5
#define BTN_VOLTAR 6

// Encoder EC11
#define ENC_A   10
#define ENC_B   11
#define ENC_BTN 12

// Saídas (Buzzer e LED RGB Cátodo Comum)
#define PINO_BUZZER 13
#define LED_R       14
#define LED_G       21
#define LED_B       47

// ============================================================================
// OBJETOS E VARIÁVEIS GLOBAIS
// ============================================================================

// Nota: se o LCD não aparecer, mude o endereço 0x27 para 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Preferences prefs;

DHT* dht = nullptr;
bool ldrEnsinado = false;

// Calibração independente dos dois LDRs
uint16_t claroQuarto = 3400, escuroQuarto = 500;
uint16_t claroMao    = 3400, escuroMao    = 500;

// Leitura de clima
float temperatura = NAN;
float umidade = NAN;
unsigned long tempoUltimoDht = 0;

// Estado do Encoder e Menu
volatile int posicaoEncoder = 0;
int ultimoEstadoClk = HIGH;
int telaAtual = 0; // 0: Principal, 1: LDRs, 2: Teste Hardware

// ============================================================================
// FUNÇÕES DE HARDWARE (LED, BUZZER, LDR)
// ============================================================================

void setLedRGB(bool r, bool g, bool b) {
  digitalWrite(LED_R, r ? HIGH : LOW);
  digitalWrite(LED_G, g ? HIGH : LOW);
  digitalWrite(LED_B, b ? HIGH : LOW);
}

void bip(int freq = 1200, int duracao = 40) {
  tone(PINO_BUZZER, freq, duracao);
}

uint16_t mediaDoLdr(uint8_t pinoLeitura) {
  uint32_t soma = 0;
  for (int i = 0; i < 32; i++) {
    soma += analogRead(pinoLeitura);
  }
  return soma / 32;
}

float valorDaLuz(uint16_t media, uint16_t valClaro, uint16_t valEscuro) {
  if (valClaro == valEscuro) return 0.0f;
  float pct = ((float)((int32_t)media - (int32_t)valEscuro) / (float)((int32_t)valClaro - (int32_t)valEscuro)) * 100.0f;
  if (pct > 100.0f) return 100.0f;
  if (pct < 0.0f) return 0.0f;
  return pct;
}

// ============================================================================
// ROTINA: ENSINAR OS LDRs (LIGAR SEGURANDO MENU)
// ============================================================================

void esperarSoltar(uint8_t pino) {
  while (digitalRead(pino) == LOW) delay(10);
  delay(80);
}

void esperarClique(uint8_t pino) {
  while (digitalRead(pino) == HIGH) delay(10);
  bip(1500, 50);
  esperarSoltar(pino);
}

void rotinaEnsinarLDR() {
  setLedRGB(0, 0, 1); // Azul indicando modo calibração
  bip(1000, 150);
  
  lcd.clear();
  lcd.print("MODO CALIBRACAO");
  lcd.setCursor(0, 1);
  lcd.print("Solte MENU...");

  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.println("ENSINANDO OS LDRs");
  oled.println("\nSolte o botao MENU");
  oled.println("para comecar...");
  oled.display();

  esperarSoltar(BTN_MENU);

  // PASSO 1: CLARO (Luz ambiente normal)
  lcd.clear();
  lcd.print("1. LUZ NORMAL");
  lcd.setCursor(0, 1);
  lcd.print("Aperte OK");

  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.println("PASSO 1: CLARO");
  oled.println("\nDeixe os 2 LDRs");
  oled.println("na luz do quarto.");
  oled.println("\n[Aperte OK]");
  oled.display();

  esperarClique(BTN_OK);
  claroQuarto = mediaDoLdr(PINO_LDR_QUARTO);
  claroMao    = mediaDoLdr(PINO_LDR_MAO);

  // PASSO 2: ESCURO (Tampar os dois LDRs)
  lcd.clear();
  lcd.print("2. TAMPE OS LDR");
  lcd.setCursor(0, 1);
  lcd.print("Aperte OK");

  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.println("PASSO 2: ESCURO");
  oled.println("\nTampe bem os 2 LDRs");
  oled.println("com os dedos.");
  oled.println("\n[Aperte OK]");
  oled.display();

  esperarClique(BTN_OK);
  escuroQuarto = mediaDoLdr(PINO_LDR_QUARTO);
  escuroMao    = mediaDoLdr(PINO_LDR_MAO);

  // Salva permanentemente na Flash do ESP32-S3
  prefs.begin("pedal_cfg", false);
  prefs.putBool("ensinado", true);
  prefs.putUShort("c_quarto", claroQuarto);
  prefs.putUShort("e_quarto", escuroQuarto);
  prefs.putUShort("c_mao", claroMao);
  prefs.putUShort("e_mao", escuroMao);
  prefs.end();

  ldrEnsinado = true;

  setLedRGB(0, 1, 0); // Verde = salvo!
  bip(1800, 100);
  delay(120);
  bip(2200, 150);

  lcd.clear();
  lcd.print("CALIBRADO E SALVO");
  oled.clearDisplay();
  oled.setCursor(0, 10);
  oled.println("Tudo salvo!");
  oled.println("DHT11 ativo no pino 15");
  oled.display();
  delay(1500);
}

// ============================================================================
// LEITURA DO ENCODER EC11
// ============================================================================

void atualizarEncoder() {
  int estadoAtualClk = digitalRead(ENC_A);
  if (estadoAtualClk != ultimoEstadoClk && estadoAtualClk == LOW) {
    if (digitalRead(ENC_B) != estadoAtualClk) {
      posicaoEncoder++;
    } else {
      posicaoEncoder--;
    }
    bip(800, 15);
  }
  ultimoEstadoClk = estadoAtualClk;
}

// ============================================================================
// ATUALIZAÇÃO DOS DISPLAYS (LCD 16x2 + OLED 0.96")
// ============================================================================

void atualizarTelas(float luzQuarto, float luzMao) {
  // --- LCD 16x2 ---
  lcd.setCursor(0, 0);
  if (telaAtual == 0) {
    lcd.print("PEDAL · MIXTAPE ");
    lcd.setCursor(0, 1);
    char linha2[17];
    snprintf(linha2, sizeof(linha2), "Q:%3.0f%%  M:%3.0f%%  ", luzQuarto, luzMao);
    lcd.print(linha2);
  } else if (telaAtual == 1) {
    lcd.print("ENCODER / BOTOES");
    lcd.setCursor(0, 1);
    char linha2[17];
    snprintf(linha2, sizeof(linha2), "Pos EC11: %4d  ", posicaoEncoder);
    lcd.print(linha2);
  }

  // --- OLED 0.96" ---
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  
  oled.setCursor(0, 0);
  oled.println("PLACA E - PEDAL");
  oled.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Linha de Clima (comportamento fiel à sua especificação)
  oled.setCursor(0, 15);
  if (!ldrEnsinado || isnan(temperatura) || isnan(umidade)) {
    oled.println("Clima: sem leitura");
  } else {
    oled.printf("Clima: %.1fC  %.0f%%\n", temperatura, umidade);
  }

  // Leituras dos LDRs
  oled.setCursor(0, 28);
  if (!ldrEnsinado) {
    oled.println("LDR: Nao ensinado");
    oled.println("(Segure MENU ao ligar)");
  } else {
    oled.printf("Quarto (P7): %.0f%%\n", luzQuarto);
    oled.printf("Mao    (P3): %.0f%%\n", luzMao);
  }

  // Rodapé com Encoder
  oled.drawLine(0, 52, 128, 52, SSD1306_WHITE);
  oled.setCursor(0, 55);
  oled.printf("EC11: %d | Tela: %d", posicaoEncoder, telaAtual + 1);

  oled.display();
}

// ============================================================================
// SETUP
// ============================================================================

void setup() {
  Serial.begin(115200);

  // Configura Botões e Encoder
  pinMode(BTN_MENU,   INPUT_PULLUP);
  pinMode(BTN_CIMA,   INPUT_PULLUP);
  pinMode(BTN_BAIXO,  INPUT_PULLUP);
  pinMode(BTN_OK,     INPUT_PULLUP);
  pinMode(BTN_VOLTAR, INPUT_PULLUP);

  pinMode(ENC_A,   INPUT_PULLUP);
  pinMode(ENC_B,   INPUT_PULLUP);
  pinMode(ENC_BTN, INPUT_PULLUP);
  ultimoEstadoClk = digitalRead(ENC_A);

  // Configura Saídas
  pinMode(PINO_BUZZER, OUTPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  setLedRGB(0, 0, 0);

  // Inicia I2C nos pinos 8 (SDA) e 9 (SCL)
  Wire.begin(I2C_SDA, I2C_SCL);

  // Inicia LCD 16x2
  lcd.init();
  lcd.backlight();

  // Inicia OLED 0.96" (endereço padrão 0x3C)
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("ERRO: OLED 0.96 nao encontrado no I2C!");
  }

  // Carrega estado da memória Flash
  prefs.begin("pedal_cfg", true);
  ldrEnsinado  = prefs.getBool("ensinado", false);
  claroQuarto  = prefs.getUShort("c_quarto", 3400);
  escuroQuarto = prefs.getUShort("e_quarto", 500);
  claroMao     = prefs.getUShort("c_mao", 3400);
  escuroMao    = prefs.getUShort("e_mao", 500);
  prefs.end();

  // Verifica se ligou segurando MENU para ensinar os LDRs
  if (digitalRead(BTN_MENU) == LOW) {
    rotinaEnsinarLDR();
  }

  // Regra de transição do pino do DHT11:
  // Enquanto não ensinar os LDRs, procura no pino 7. Depois, usa o pino 15.
  if (ldrEnsinado) {
    dht = new DHT(PINO_DHT_NOVO, DHT11);
    setLedRGB(0, 1, 0); // Verde: pronto
  } else {
    dht = new DHT(PINO_DHT_ANTIGO, DHT11);
    setLedRGB(1, 1, 0); // Amarelo: aguardando calibração
  }
  dht->begin();

  Serial.println("===== PEDAL (PLACA E) INICIADO =====");
}
// ============================================================================
// LOOP PRINCIPAL
// ============================================================================

void loop() {
  atualizarEncoder();

  // Leitura rápida dos botões com feedback sonoro e visual
  if (digitalRead(BTN_MENU) == LOW) {
    telaAtual = (telaAtual + 1) % 2;
    bip(1200, 30);
    esperarSoltar(BTN_MENU);
  }
  
  if (digitalRead(BTN_CIMA) == LOW) {
    posicaoEncoder++;
    setLedRGB(0, 0, 1);
    bip(1400, 25);
    esperarSoltar(BTN_CIMA);
  }
  
  if (digitalRead(BTN_BAIXO) == LOW) {
    posicaoEncoder--;
    setLedRGB(1, 0, 1);
    bip(1000, 25);
    esperarSoltar(BTN_BAIXO);
  }
  
  if (digitalRead(BTN_OK) == LOW || digitalRead(ENC_BTN) == LOW) {
    setLedRGB(0, 1, 0);
    bip(1800, 40);
    while (digitalRead(BTN_OK) == LOW || digitalRead(ENC_BTN) == LOW) delay(10);
  }
  
  if (digitalRead(BTN_VOLTAR) == LOW) {
    posicaoEncoder = 0;
    setLedRGB(1, 0, 0);
    bip(700, 50);
    esperarSoltar(BTN_VOLTAR);
  }

  // Leitura do DHT11 a cada 2 segundos
  if (millis() - tempoUltimoDht >= 2000) {
    tempoUltimoDht = millis();
    if (ldrEnsinado) {
      float t = dht->readTemperature();
      float h = dht->readHumidity();
      if (!isnan(t) && !isnan(h)) {
        temperatura = t;
        umidade = h;
      }
    }
  }

  // Leitura dos LDRs
  float pctQuarto = 0.0f;
  float pctMao    = 0.0f;

  if (ldrEnsinado) {
    pctQuarto = valorDaLuz(mediaDoLdr(PINO_LDR_QUARTO), claroQuarto, escuroQuarto);
    pctMao    = valorDaLuz(mediaDoLdr(PINO_LDR_MAO), claroMao, escuroMao);
  }

  // Atualiza os dois displays I2C a cada 100 ms
  static unsigned long ultimoDisplay = 0;
  if (millis() - ultimoDisplay >= 100) {
    ultimoDisplay = millis();
    atualizarTelas(pctQuarto, pctMao);
  }
}
