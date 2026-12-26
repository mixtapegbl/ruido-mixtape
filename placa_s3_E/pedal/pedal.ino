// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// PEDAL · Placa E (controle) — botões, encoder, LCD, OLED, DHT11, LDR e buzzer
// Grave o AMP na Placa V.
//
// Na luta o OLED mostra o que o inimigo vai fazer e as provas (comum/provas.h):
// girar, seguir o ritmo, repetir botões... A nota sai daqui, medida no instante do aperto:
// o atraso do rádio não estraga a mira.
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI
// Bibliotecas: "DHT sensor library" e "Adafruit SSD1306" (as duas da Adafruit; a segunda traz a "Adafruit GFX")
//
// Arquivos desta pasta:
//   pedal.ino       botões, rádio e OLED
//   lcd.h           o LCD 16x2 como telinha de pontos
//   animacoes.h     as animações do LCD
//   luz.h           os dois LDR: luz do quarto e a sua mão
//   minha_luz.h     o valor dos LDR, de 0 a 4095, e os dois limites
// ============================================================================

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_mac.h>
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- MATRIZ DE PINOS DA PLACA E ---------------------------------------------
#define I2C_SDA     8
#define I2C_SCL     9
#define BTN_MENU    1
#define BTN_CIMA    2
#define BTN_BAIXO   4
#define BTN_OK      5
#define BTN_VOLTAR  6
// LDR 1 no 7, LDR 2 no 3 e DHT11 no 15: em luz.h
#define ENC_A      10   // EC11: pino da ponta (lado de 3 pinos)
#define ENC_B      11   // EC11: pino da outra ponta
#define ENC_SW     12   // EC11: um dos 2 pinos do botão (o outro vai no GND)
                        // EC11: pino do MEIO (C) vai no GND · não usa VCC
#define TRANSICOES_POR_CLIQUE 4   // se precisar de 2 cliques para andar 1, troque para 2
#define BUZZER     13
#define LED_R      14
#define LED_G      21
#define LED_B      47
#define LED_PLACA  48

#include "../../comum/mensagem.h"   // Mensagem, MACs e canal do rádio
#include "../../comum/provas.h"     // as provas da luta: iguais nas duas placas
#include "animacoes.h"
#include "luz.h"

const char* NOMES[] = { "MENU", "CIMA", "BAIXO", "OK", "VOLTAR", "ENC OK", "ENC GIRO" };

// --- OBJETOS -----------------------------------------------------------------
Lcd lcd;
bool lcdOk = false;
Adafruit_SSD1306 oled(128, 64, &Wire, -1);   // endereço 0x3C
bool oledOk = false;
DHT dht(PINO_DHT, DHT11);

// o que aparece no OLED
char oledBotao[12] = "---";
int  oledEncoder = 0;
float oledTemp = NAN, oledUmid = NAN;
bool oledConectado = false;
bool oledMudou = true;

volatile uint32_t ultimoContatoV = 0;   // millis da última mensagem recebida da V
volatile bool chegouLcd = false;
Mensagem lcdRecebido;
volatile uint32_t lcdQuando = 0;         // millis em que chegou
bool lcdMudou = true;                    // tem texto novo para escrever
bool fimDaFita = false;                  // parado na tela da morte: os rolos giram
uint32_t ultimoToque = 0;                // para o LCD saber quando você está parado
uint32_t contadorEnvio = 0;

// --- LUTA: o que o AMP mandou para o OLED ------------------------------------
struct CenaDaLuta {
  uint8_t tela = OLED_NORMAL;            // CenaOled
  uint8_t intencao = 0;
  uint32_t numero = 0;
  uint32_t inicio = 0;                   // quando ela começou, no relógio desta placa
  char titulo[17] = "", texto[17] = "";  // na prova, "texto" guarda os números da Prova
};
CenaDaLuta cenaChegando, cena;           // a primeira o rádio escreve; a segunda o loop usa
volatile bool chegouCena = false;
volatile uint32_t ultimaCena = 0;        // millis da última mensagem de luta
portMUX_TYPE travaCena = portMUX_INITIALIZER_UNLOCKED;

// o OK da prova é pego por interrupção: vale o instante exato do aperto
volatile bool golpeArmado = false, golpeChegou = false;
volatile uint32_t golpeEm = 0;
Jogo jogo;                               // a prova que está rolando
uint8_t notaMandada = 0;                 // quantas vezes a nota já foi mandada

// --- BOTÕES: debounce + segurar 2 s ----------------------------------------
struct EstadoBotao {
  uint8_t pino;
  bool apertado = false;
  bool segurouEnviado = false;
  uint32_t desde = 0;
  uint32_t ultimaMudanca = 0;
};
EstadoBotao botoes[] = { {BTN_MENU}, {BTN_CIMA}, {BTN_BAIXO}, {BTN_OK}, {BTN_VOLTAR}, {ENC_SW} };
const uint8_t QTD_BOTOES = sizeof(botoes) / sizeof(botoes[0]);

// --- ENCODER -----------------------------------------------------------------
volatile int encPassos = 0;
volatile uint8_t encUltimo = 0;
void IRAM_ATTR lerEncoder() {
  // tabela de quadratura: ignora ruído e conta 1 passo por "clique"
  static const int8_t tabela[16] = {0,-1,1,0, 1,0,0,-1, -1,0,0,1, 0,1,-1,0};
  static int8_t acumulado = 0;
  uint8_t agora = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  acumulado += tabela[(encUltimo << 2) | agora];
  encUltimo = agora;
  if (acumulado >= TRANSICOES_POR_CLIQUE)  { encPassos++; acumulado = 0; }
  if (acumulado <= -TRANSICOES_POR_CLIQUE) { encPassos--; acumulado = 0; }
}

void IRAM_ATTR aoApertarOk() {
  if (!golpeArmado) return;
  uint32_t agora = millis();
  delayMicroseconds(60);                 // pulso mais curto que isso é ruído do fio
  if (digitalRead(BTN_OK) == HIGH && digitalRead(ENC_SW) == HIGH) return;
  golpeArmado = false;
  golpeEm = agora;
  golpeChegou = true;
}

// --- LEDs e som ---------------------------------------------------------------
void ledRgb(bool r, bool g, bool b) { digitalWrite(LED_R, r); digitalWrite(LED_G, g); digitalWrite(LED_B, b); }
void ledPlaca(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(LED_PLACA, r, g, b); }
void bip(uint16_t freq, uint16_t ms) { tone(BUZZER, freq, ms); }

// --- ESP-NOW -------------------------------------------------------------------
// 0 = esperando a resposta, 1 = o AMP recebeu, 2 = não recebeu
volatile uint8_t resultadoEnvio = 0;
volatile int8_t sinalDbm = 0;            // força do sinal do AMP (perto de -40 é forte, -80 é fraco)
uint32_t enviosFalhos = 0;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
void aoEnviar(const esp_now_send_info_t* info, esp_now_send_status_t status) {
#else
void aoEnviar(const uint8_t* mac, esp_now_send_status_t status) {
#endif
  resultadoEnvio = (status == ESP_NOW_SEND_SUCCESS) ? 1 : 2;
}

void aoReceber(const esp_now_recv_info_t* info, const uint8_t* dados, int tam) {
  if (tam != sizeof(Mensagem)) return;
  if (memcmp(info->src_addr, macPlacaV, 6) != 0) return;   // só aceita a Placa V
  ultimoContatoV = millis();
  sinalDbm = info->rx_ctrl->rssi;
  const Mensagem* m = (const Mensagem*)dados;
  if (m->tipo == MSG_LCD) {
    portENTER_CRITICAL(&travaCena);
    memcpy(&lcdRecebido, m, sizeof(Mensagem));
    lcdQuando = millis();
    chegouLcd = true;
    portEXIT_CRITICAL(&travaCena);
  } else if (m->tipo == MSG_BATALHA) {
    uint32_t inicio = millis() - (uint32_t)m->umidade;
    ultimaCena = millis();
    portENTER_CRITICAL(&travaCena);
    CenaDaLuta& c = cenaChegando;
    if (c.numero != m->contador || c.tela != m->botao) {
      c.tela = m->botao;
      c.intencao = m->acao;
      c.numero = m->contador;
      c.inicio = inicio;
      memcpy(c.titulo, m->linha1, sizeof(c.titulo));
      memcpy(c.texto, m->linha2, sizeof(c.texto));
      chegouCena = true;
    } else if ((int32_t)(c.inicio - inicio) > 0) {
      c.inicio = inicio;                 // esta repetição atrasou menos: acerta o relógio
      chegouCena = true;
    }
    portEXIT_CRITICAL(&travaCena);
  }
}

// Manda e espera a confirmação. Se falhar, tenta de novo com o MESMO contador:
// assim o AMP percebe a repetição e não conta o botão duas vezes.
void enviar(Mensagem& m, uint8_t tentativas = 1) {
  m.contador = ++contadorEnvio;
  for (uint8_t i = 0; i < tentativas; i++) {
    resultadoEnvio = 0;
    if (esp_now_send(macPlacaV, (uint8_t*)&m, sizeof(Mensagem)) == ESP_OK) {
      uint32_t inicio = millis();
      while (resultadoEnvio == 0 && millis() - inicio < 20) {
        delay(1);
      }
    }
    if (resultadoEnvio == 1) return;
    enviosFalhos++;
  }
}

void enviarBotao(uint8_t botao, uint8_t acao, int8_t giro = 0) {
  Mensagem m = {};
  m.tipo = MSG_BOTAO; m.botao = botao; m.acao = acao; m.giro = giro;
  enviar(m, 5);                          // botão é importante: até 5 tentativas
  if (botao == B_ENC_GIRO) oledEncoder += giro;
  else snprintf(oledBotao, sizeof(oledBotao), "%s%s", NOMES[botao], acao == SEGUROU ? "*" : "");
  oledMudou = true;
  Serial.printf("-> %s %s\n", NOMES[botao], botao == B_ENC_GIRO ? (giro > 0 ? "+1" : "-1") : (acao == SEGUROU ? "(segurou)" : ""));
}

void enviarNota() {
  Mensagem m = {};
  m.tipo = MSG_GOLPE;
  m.temperatura = jogo.nota;
  m.umidade = cena.numero;
  enviar(m, 5);
}

// como você está indo: o AMP só usa para desenhar, então pode se perder
void enviarEspelho() {
  Mensagem m = {};
  m.tipo = MSG_PROVA;
  m.umidade = cena.numero;
  m.temperatura = jogo.pos;
  m.giro = (int8_t)constrain(jogo.medidor, 0.0f, 100.0f);
  memcpy(m.linha1, &jogo.acertos, 2);
  memcpy(m.linha1 + 2, &jogo.erros, 2);
  m.linha1[4] = jogo.passo;
  esp_now_send(macPlacaV, (uint8_t*)&m, sizeof(Mensagem));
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
  memcpy(peer.peer_addr, macPlacaV, 6);
  peer.channel = CANAL_RADIO;
  peer.encrypt = false;
  return esp_now_add_peer(&peer) == ESP_OK;
}

// --- OLED NA LUTA ---------------------------------------------------------------
void textoNoMeio(const char* t, int y, uint8_t tamanho) {
  oled.setTextSize(tamanho);
  int x = (128 - (int)strlen(t) * 6 * tamanho) / 2;
  oled.setCursor(x < 0 ? 0 : x, y);
  oled.print(t);
}

void iconeIntencao(int x, int y) {
  switch (cena.intencao) {
    case VAI_ATACAR:                                       // lâmina
      oled.fillTriangle(x + 6, y + 26, x + 28, y, x + 33, y + 5, SSD1306_WHITE);
      oled.fillTriangle(x + 6, y + 26, x + 11, y + 31, x + 33, y + 5, SSD1306_WHITE);
      oled.fillRect(x, y + 30, 12, 6, SSD1306_WHITE);
      break;
    case VAI_FORTE:                                        // caveira
      oled.fillCircle(x + 17, y + 13, 13, SSD1306_WHITE);
      oled.fillRect(x + 9, y + 23, 17, 12, SSD1306_WHITE);
      oled.fillCircle(x + 11, y + 13, 4, SSD1306_BLACK);
      oled.fillCircle(x + 23, y + 13, 4, SSD1306_BLACK);
      oled.fillTriangle(x + 17, y + 18, x + 14, y + 23, x + 20, y + 23, SSD1306_BLACK);
      for (int k = 0; k < 3; k++) oled.drawFastVLine(x + 13 + k * 4, y + 28, 7, SSD1306_BLACK);
      break;
    case VAI_GUARDAR:                                      // escudo
      oled.fillRect(x + 3, y + 1, 29, 17, SSD1306_WHITE);
      oled.fillTriangle(x + 3, y + 18, x + 31, y + 18, x + 17, y + 35, SSD1306_WHITE);
      oled.fillRect(x + 15, y + 6, 5, 20, SSD1306_BLACK);
      oled.fillRect(x + 8, y + 11, 19, 5, SSD1306_BLACK);
      break;
    default:                                               // raio
      oled.fillTriangle(x + 21, y, x + 4, y + 20, x + 19, y + 18, SSD1306_WHITE);
      oled.fillTriangle(x + 14, y + 15, x + 30, y + 13, x + 10, y + 35, SSD1306_WHITE);
      break;
  }
}

// pinta a prova no OLED: 128 x 48 pontos, embaixo da linha do título
struct TelaOled {
  void caixa(int x, int y, int w, int h, uint8_t cor) {
    if (w <= 0 || h <= 0) return;
    if (cor == CP_FRACA && w > 2 && h > 2) {                 // cinza de mentira: ponto sim, ponto não
      for (int b = y; b < y + h; b++) for (int a = x + (b & 1); a < x + w; a += 2) oled.drawPixel(a, b + 16, SSD1306_WHITE);
      return;
    }
    oled.fillRect(x, y + 16, w, h, cor == CP_VOCE ? SSD1306_INVERSE : cor == CP_FUNDO ? SSD1306_BLACK : SSD1306_WHITE);
  }
  void borda(int x, int y, int w, int h, uint8_t) { oled.drawRect(x, y + 16, w, h, SSD1306_WHITE); }
  void bola(int x, int y, int raio, uint8_t cor) { oled.fillCircle(x, y + 16, raio, cor == CP_FUNDO ? SSD1306_BLACK : SSD1306_WHITE); }
  void tri(int a, int b, int c, int d, int e, int f, uint8_t cor) {
    if (cor == CP_FRACA) oled.drawTriangle(a, b + 16, c, d + 16, e, f + 16, SSD1306_WHITE);
    else oled.fillTriangle(a, b + 16, c, d + 16, e, f + 16, SSD1306_WHITE);
  }
  void texto(int x, int y, const char* t, uint8_t tamanho, uint8_t) {
    oled.setTextSize(tamanho);
    oled.setCursor(max(0, x - (int)strlen(t) * 3 * tamanho), y + 16);
    oled.print(t);
  }
};

void desenharOledDaLuta() {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);

  if (cena.tela == OLED_INTENCAO) {
    const char* CURTO[] = { "ATACA", "FORTE!", "PROTEGE", "TRUQUE" };
    textoNoMeio(cena.titulo, 0, 1);
    oled.drawFastHLine(0, 11, 128, SSD1306_WHITE);
    iconeIntencao(2, 20);
    oled.setTextSize(1);
    oled.setCursor(44, 20);
    oled.print("Ele vai:");
    oled.setTextSize(2);
    oled.setCursor(42, 34);
    oled.print(CURTO[cena.intencao & 3]);

  } else if (cena.tela == OLED_PROVA) {
    uint32_t ms = millis() - cena.inicio;
    // no golpe forte dá para se esconder: o título fica revezando
    bool podeEsconder = ldrMao.ligado && cena.intencao == VAI_FORTE && jogo.p.tipo < PRIMEIRA_DE_ATAQUE;
    const char* titulo = maoTampando && podeEsconder ? "ESCONDIDO..." : podeEsconder && ms / 700 % 2 ? "OU TAMPE O LDR" : textoDaProva(jogo.p).curto;
    textoNoMeio(titulo, 3, 1);
    TelaOled tela;
    desenharProva(tela, jogo, ms);

  } else {
    textoNoMeio(cena.titulo, 4, 1);
    oled.drawFastHLine(0, 16, 128, SSD1306_WHITE);
    textoNoMeio(cena.texto, strlen(cena.texto) <= 10 ? 30 : 34, strlen(cena.texto) <= 10 ? 2 : 1);
  }
  oled.display();
}

// --- OLED NO MAPA ---------------------------------------------------------------
void desenharOled() {
  if (!oledOk) return;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("RUIDO  Placa E");
  oled.setCursor(92, 0);
  oled.print(oledConectado ? "LINK" : "----");
  if (oledConectado) oled.fillCircle(122, 3, 3, SSD1306_WHITE); else oled.drawCircle(122, 3, 3, SSD1306_WHITE);
  oled.drawFastHLine(0, 10, 128, SSD1306_WHITE);

  oled.setCursor(0, 14);
  oled.print("Ultimo botao:");
  oled.setTextSize(2);
  oled.setCursor(0, 25);
  oled.print(oledBotao);

  oled.setTextSize(1);
  oled.setCursor(0, 45);
  if (ldrQuarto.ligado || ldrMao.ligado) {
    // de 0 a 4095 · o asterisco diz que o jogo sentiu
    if (ldrQuarto.ligado) oled.printf("Luz %d%s", ldrQuarto.luz, quartoEscuro ? "*" : "");
    oled.setCursor(66, 45);
    if (ldrMao.ligado) oled.printf("Mao %d%s", ldrMao.luz, maoTampando ? "*" : "");
  } else {
    oled.printf("Encoder: %d", oledEncoder);
  }
  oled.setCursor(0, 56);
  if (isnan(oledTemp)) oled.print("Clima: sem leitura");
  else oled.printf("Clima: %.1fC  %.0f%%", oledTemp, oledUmid);
  oled.display();
}

// --- LCD ------------------------------------------------------------------------
void mostrarTexto(const char* l1, const char* l2) {
  if (strcmp(l1, lcdE.agora.l[0]) || strcmp(l2, lcdE.agora.l[1])) {
    strlcpy(lcdE.agora.l[0], l1, 17);
    strlcpy(lcdE.agora.l[1], l2, 17);
    lcdMudou = true;
    fimDaFita = false;
    ultimoToque = millis();
  }
}

// o AMP repete o texto a cada segundo; a animação só começa se o acontecimento é novo
void lerTextoDoAmp() {
  static uint32_t ultimoAcontecimento = 0;
  if (!chegouLcd) return;
  portENTER_CRITICAL(&travaCena);
  Mensagem m = lcdRecebido;
  uint32_t quando = lcdQuando;
  chegouLcd = false;
  portEXIT_CRITICAL(&travaCena);

  lcdE.perigo = m.acao & 15;
  lcdE.area = m.giro;
  lcdE.corrupcao = m.temperatura;
  bool novo = m.contador != ultimoAcontecimento;
  if (novo) lcdE.antes = lcdE.agora;
  mostrarTexto(m.linha1, m.linha2);
  if (!novo) return;
  ultimoAcontecimento = m.contador;
  uint32_t atraso = m.umidade;
  if (m.botao == LCD_NADA || m.botao >= LCD_QUANTAS || atraso >= ANIMACOES[m.botao].dura) return;
  if (lcdE.anim == LCD_LIGAR) return;    // a abertura vai até o fim
  comecarAnimacao(m.botao, m.acao >> 4);
  lcdE.inicio = quando - atraso;
  fimDaFita = m.botao == LCD_MORTE;
}

// parado no mapa: o coração bate e, com o Ruído alto ou o quarto escuro, alguém sussurra
void descansar(Quadro& q, uint32_t parado) {
  uint32_t volta = parado / 10000, ms = parado % 10000;
  if (ms < 3800) coracao(q, ms);
  else if ((lcdE.corrupcao >= 34 || quartoEscuro) && ms >= 5600 && ms < 6950) sussurro(q, ms - 5600, volta * 3 + lcdE.area);
  else textos(q, lcdE.agora);
}

void cuidarDoLcd() {
  static uint32_t ultimoQuadro = 0;
  static Quadro q;
  lerTextoDoAmp();
  lcd.cuidar();
  if (!lcdOk || !lcd.livre() || millis() - ultimoQuadro < 55) return;

  bool mira = cena.tela == OLED_PROVA;
  if (mira) lcdE.anim = LCD_NADA;                    // na mira o LCD fica quieto
  uint32_t parado = millis() - ultimoToque;
  q.limpa();
  if (animando()) {
    ANIMACOES[lcdE.anim].desenha(q, millis() - lcdE.inicio);
    lcdMudou = true;                                 // no fim, escreve o texto limpo
  } else if (!oledConectado) {
    semSinal(q, millis());
  } else if (fimDaFita && !mira) {
    fitaParada(q, millis());
  } else if (lcdE.perigo != SEM_DESCANSO && !mira && parado > 6000) {
    descansar(q, parado - 6000);
    lcdMudou = true;
  } else if (lcdMudou) {
    textos(q, lcdE.agora);
    lcdMudou = false;
  } else {
    return;
  }
  ultimoQuadro = millis();
  lcd.mostrar(q);
}

// ----------------------------------------------------------------------------
void mostrarMac() {
  uint8_t mac[6];
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  Serial.println("==============================================");
  Serial.printf ("[PLACA E] MAC: %02X:%02X:%02X:%02X:%02X:%02X\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.printf ("uint8_t macPlacaE[] = {0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X, 0x%02X};\n",
                 mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.println("==============================================");
}

void setup() {
  Serial.begin(115200);
  delay(1200);

  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);
  ledRgb(0, 0, 1);
  ledPlaca(0, 0, 40);
  for (uint8_t i = 0; i < QTD_BOTOES; i++) pinMode(botoes[i].pino, INPUT_PULLUP);
  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  encUltimo = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  attachInterrupt(digitalPinToInterrupt(ENC_A), lerEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B), lerEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(BTN_OK), aoApertarOk, FALLING);
  attachInterrupt(digitalPinToInterrupt(ENC_SW), aoApertarOk, FALLING);

  Wire.begin(I2C_SDA, I2C_SCL);
  prepararFonte();
  lcdOk = lcd.comecar();
  Serial.printf("LCD: %s (endereco 0x%02X)\n", lcdOk ? "OK" : "nao encontrado (confira SDA 8 e SCL 9)", lcd.onde());
  oledOk = oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  Serial.printf("OLED: %s\n", oledOk ? "OK" : "não encontrado (confira SDA 8, SCL 9 e endereço 0x3C)");
  if (oledOk) { oled.clearDisplay(); oled.display(); }

  iniciarLuz();
  dht.begin();
  Serial.printf("DHT11 no pino %d\n", PINO_DHT);

  mostrarMac();
  bip(1200, 80);

  bool ok = iniciarRadio();
  Serial.printf("ESP-NOW: %s (canal %d)\n", ok ? "OK" : "FALHOU", CANAL_RADIO);
  if (ok) comecarAnimacao(LCD_LIGAR);
  else mostrarTexto("O radio falhou", "Aperte o RST");
}

bool emProva() { return cena.tela == OLED_PROVA; }

int pegarPassos() {
  noInterrupts();
  int passos = encPassos;
  encPassos = 0;
  interrupts();
  return passos;
}

void cuidarDaLuta() {
  if (chegouCena) {
    portENTER_CRITICAL(&travaCena);
    CenaDaLuta nova = cenaChegando;
    chegouCena = false;
    portEXIT_CRITICAL(&travaCena);
    bool outra = nova.numero != cena.numero || nova.tela != cena.tela;
    cena = nova;
    if (outra) {
      golpeArmado = false;
      golpeChegou = false;
      notaMandada = 0;
      if (emProva()) {
        Prova p;
        memcpy(&p, cena.texto, sizeof(p));
        jogo.comecar(p);
        pegarPassos();                   // o giro do menu não vale aqui
      }
    }
    oledMudou = true;
  }
  // o AMP repete a cena 4 vezes por segundo: se parou, a luta acabou ou o rádio caiu
  if (cena.tela != OLED_NORMAL && millis() - ultimaCena > 2500) {
    golpeArmado = false;
    cena = CenaDaLuta();
    portENTER_CRITICAL(&travaCena);
    cenaChegando = CenaDaLuta();
    portEXIT_CRITICAL(&travaCena);
    oledMudou = true;
  }
  if (!emProva()) return;

  // só arma com o OK solto: quem entrou na prova segurando precisa soltar antes
  if (!golpeArmado && !golpeChegou && millis() - cena.inicio >= 100) {
    const EstadoBotao& ok = botoes[B_OK];
    const EstadoBotao& giro = botoes[B_ENC_SW];
    bool soltos = digitalRead(BTN_OK) == HIGH && digitalRead(ENC_SW) == HIGH && !ok.apertado && !giro.apertado;
    if (soltos && millis() - ok.ultimaMudanca > 30 && millis() - giro.ultimaMudanca > 30) golpeArmado = true;
  }
  if (golpeChegou) {
    golpeChegou = false;
    jogo.apertar(B_OK, golpeEm - cena.inicio);
  }
  int passos = pegarPassos();
  if (passos) {
    ultimoToque = millis();
    jogo.girar(passos, millis() - cena.inicio);
  }
  jogo.andar(millis() - cena.inicio);
  if (jogo.somMs) {
    bip(jogo.somHz, jogo.somMs);
    jogo.somMs = 0;
  }

  static uint32_t ultimoEspelho = 0;
  if (!jogo.acabou && millis() - ultimoEspelho >= 60) {
    ultimoEspelho = millis();
    enviarEspelho();
  }
  // a nota vai até o AMP trocar de cena: se o rádio falhar, tenta de novo
  static uint32_t ultimaNota = 0;
  if (jogo.acabou && notaMandada < 12 && (notaMandada == 0 || millis() - ultimaNota >= 120)) {
    ultimaNota = millis();
    if (notaMandada++ == 0) Serial.printf("-> PROVA %d: nota %d\n", jogo.p.tipo, jogo.nota);
    enviarNota();
  }
}

void loop() {
  uint32_t agora = millis();
  cuidarDaLuta();

  // --- botões ---
  for (uint8_t i = 0; i < QTD_BOTOES; i++) {
    EstadoBotao& b = botoes[i];
    bool lido = digitalRead(b.pino) == LOW;
    if (lido != b.apertado && agora - b.ultimaMudanca > 30) {   // debounce 30 ms
      b.ultimaMudanca = agora;
      b.apertado = lido;
      if (lido) {
        b.desde = agora;
        ultimoToque = agora;
        b.segurouEnviado = false;
        bool ok = i == B_OK || i == B_ENC_SW;
        if (emProva()) {                         // na prova o botão joga aqui mesmo (o OK vem pela interrupção)
          b.segurouEnviado = true;
          if (!ok) jogo.apertar(i, agora - cena.inicio);
        } else if (ok) {                         // o OK responde ao apertar, sem esperar soltar
          b.segurouEnviado = true;
          enviarBotao(i, CLIQUE);
          bip(1800, 30);
        }
      }
      else if (!b.segurouEnviado) { enviarBotao(i, CLIQUE); bip(1800, 30); }
    }
    if (b.apertado && !b.segurouEnviado && agora - b.desde >= 2000) {
      b.segurouEnviado = true;
      enviarBotao(i, SEGUROU);
      bip(900, 120);
    }
  }

  // --- encoder ---
  int passos = emProva() ? 0 : pegarPassos();
  if (passos) ultimoToque = agora;
  while (passos > 0) { enviarBotao(B_ENC_GIRO, CLIQUE, +1); bip(2400, 8); passos--; }
  while (passos < 0) { enviarBotao(B_ENC_GIRO, CLIQUE, -1); bip(2000, 8); passos++; }

  // --- ping e clima ---
  static uint32_t ultimoPing = 0, ultimoClima = 0;
  if (agora - ultimoPing >= 300) {        // vários por segundo: perder um ou outro não derruba
    ultimoPing = agora;
    Mensagem m = {}; m.tipo = MSG_PING; enviar(m);
  }
  if (agora - ultimoClima >= 5000 && !emProva()) {   // ler o DHT trava a placa por uns ms
    ultimoClima = agora;
    Mensagem m = {}; m.tipo = MSG_CLIMA;
    m.temperatura = dht.readTemperature();
    m.umidade     = dht.readHumidity();
    enviar(m);
    oledTemp = m.temperatura; oledUmid = m.umidade; oledMudou = true;
    Serial.printf("-> CLIMA %.1f C  %.0f %%\n", m.temperatura, m.umidade);
  }

  // --- LDR: o AMP sabe na hora que você tampou, e a cada segundo como está a luz ---
  static uint32_t ultimaLuz = 0;
  static uint8_t luzRepetir = 0;
  if (cuidarDaLuz()) luzRepetir = 2;                 // duas vezes, se uma se perder
  if ((ldrQuarto.ligado || ldrMao.ligado) && (luzRepetir || agora - ultimaLuz >= 1000)) {
    ultimaLuz = agora;
    if (luzRepetir) luzRepetir--;
    Mensagem m = {};
    m.tipo = MSG_LUZ;
    m.giro = ldrQuarto.luz * 100 / LUZ_MAXIMA;
    m.acao = (ldrQuarto.ligado ? LUZ_TEM_QUARTO : 0) | (ldrMao.ligado ? LUZ_TEM_MAO : 0) | (quartoEscuro ? LUZ_ESCURO : 0) | (maoTampando ? LUZ_TAMPADO : 0);
    enviar(m, 5);
  }
  static uint32_t ultimaTela = 0, ultimoValor = 0;
  if (agora - ultimaTela >= 300) { ultimaTela = agora; oledMudou = true; }
  if (agora - ultimoValor >= 3000) {
    ultimoValor = agora;
    Serial.printf("[LUZ] quarto %d%s · mao %d%s\n", ldrQuarto.luz, quartoEscuro ? " (escuro)" : "", ldrMao.luz, maoTampando ? " (tampado)" : "");
  }

  // --- LCD: recebe o texto e desenha o próximo quadro ---
  cuidarDoLcd();

  static uint32_t ultimoRelato = 0;
  if (agora - ultimoRelato >= 5000) {
    ultimoRelato = agora;
    Serial.printf("[RADIO] sinal do AMP %d dBm · enviados %lu · falhas %lu\n",
                  sinalDbm, (unsigned long)contadorEnvio, (unsigned long)enviosFalhos);
  }

  // --- status da conexão: LED onboard + LED RGB ---
  static bool conectadoAntes = false;
  // millis() de novo, e não "agora": o sinal pode ter chegado durante o DHT ou o LCD,
  // e aí a conta com o "agora" antigo dava negativo e acusava SEM SINAL à toa
  uint32_t contato = ultimoContatoV;
  bool conectado = contato && (millis() - contato < 3000);
  if (conectado != conectadoAntes) {
    conectadoAntes = conectado;
    oledConectado = conectado; oledMudou = true;
    lcdMudou = true;
    if (conectado) { ledPlaca(0, 40, 0); ledRgb(0, 1, 0); bip(1500, 60); Serial.println("== CONECTADO na Placa V =="); }
    else {
      ledPlaca(40, 0, 0); ledRgb(1, 0, 0); Serial.println("== SEM SINAL da Placa V ==");
    }
  }

  // --- OLED: na prova ele se mexe sempre; fora dela, só quando algo muda ---
  static uint32_t ultimoOled = 0;
  if (emProva() ? agora - ultimoOled >= 30 : oledMudou && agora - ultimoOled >= 50) {
    ultimoOled = agora;
    oledMudou = false;
    if (cena.tela == OLED_NORMAL) desenharOled();
    else if (oledOk) desenharOledDaLuta();
  }
}
