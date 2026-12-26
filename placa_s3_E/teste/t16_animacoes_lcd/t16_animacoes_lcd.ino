// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// Teste 16 · Placa E (PEDAL): passa todas as animações do LCD, uma por uma
// Não precisa do AMP, do rádio nem do OLED.
//
//   CIMA / BAIXO = anterior / próxima      OK = repete a mesma
//   Sem apertar nada, ela passa sozinha para a próxima.
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI
// ============================================================================
#include <Wire.h>
#include "../../../comum/mensagem.h"
#include "../../pedal/animacoes.h"

#define I2C_SDA    8
#define I2C_SCL    9
#define BTN_CIMA   2
#define BTN_BAIXO  4
#define BTN_OK     5

struct Cena {
  const char* nome;
  uint8_t anim, valor, area;
  Textos antes, agora;
};
const Cena CENAS[] = {
  { "Ligar",               LCD_LIGAR,    0, 1, { { "", "" } },                              { { "[^] >", "Luz piscando" } } },
  { "Troca de area",       LCD_TROCA,    0, 2, { { "CHEFE VENCIDO!", "+100XP +50S$ OK>" } }, { { "AREA 2", "Esgoto" } } },
  { "Monstro aparece",     LCD_GARRA,    0, 1, { { " <  [^] >", "Camara fria" } },          { { "RATO-FIO", "Apareceu!" } } },
  { "Chefe 1: prensa",     LCD_CHEFE,    0, 1, { { "[^]", "Cheiro de oleo" } },             { { "ESTEIRA-MAE", "CHEFE DA AREA!" } } },
  { "Chefe 2: boca",       LCD_CHEFE,    0, 2, { { "[^]", "Agua subindo" } },               { { "BOCA DO BUEIRO", "CHEFE DA AREA!" } } },
  { "Chefe 3: dedos",      LCD_CHEFE,    0, 3, { { "[^]", "No ar" } },                      { { "TRANSMISSAO", "CHEFE DA AREA!" } } },
  { "Chefe 4: grito",      LCD_CHEFE,    0, 4, { { "[^]", "Velas apagadas" } },             { { "SOPRANO CEGA", "CHEFE DA AREA!" } } },
  { "Chefe 5: cordas",     LCD_CHEFE,    0, 5, { { "[^]", "O palco" } },                    { { "O MAESTRO", "CHEFE DA AREA!" } } },
  { "Golpe",               LCD_GOLPE,    0, 1, { { "", "" } },                              { { "RATO-FIO", "Acertou -5" } } },
  { "Critico",             LCD_CRITICO,  0, 1, { { "", "" } },                              { { "RATO-FIO", "CRITICO! -10" } } },
  { "Errou a defesa",      LCD_APANHA,   0, 1, { { "", "" } },                              { { "RATO-FIO", "-9  vida 31" } } },
  { "Defesa perfeita",     LCD_APANHA,   2, 1, { { "", "" } },                              { { "RATO-FIO", "-1  vida 39" } } },
  { "Vitoria",             LCD_VITORIA,  0, 1, { { "OPERARIO OCO", "" } },                  { { "VITORIA!", "+10XP +5S$ OK>" } } },
  { "Nivel novo",          LCD_NIVEL,    0, 1, { { "RATO-FIO", "" } },                      { { "NIVEL 2!", "+10XP +5S$ OK>" } } },
  { "Morte",               LCD_MORTE,    0, 1, { { "ESTEIRA-MAE", "-12  vida 0" } },        { { "FIM DA FITA", "OK rebobina" } } },
  { "Rebobinar",           LCD_REBOBINA, 0, 1, { { "FIM DA FITA", "OK rebobina" } },        { { "[^] >", "Fita rebobinada" } } },
  { "Bau",                 LCD_BAU,      0, 1, { { "", "" } },                              { { "[<]", "+10S$ +1 Oleo" } } },
  { "Chave",               LCD_CHAVE,    0, 1, { { "", "" } },                              { { "[<]", "Pegou a chave!" } } },
  { "Porta trancada",      LCD_TRANCADA, 0, 1, { { "", "" } },                              { { "[<] >", "Porta trancada!" } } },
  { "Altar",               LCD_ALTAR,    0, 1, { { "", "" } },                              { { "[<] >", "Vida/mana cheias" } } },
  { "Fita perdida",        LCD_FITA,     0, 1, { { "", "" } },                              { { "[<] >", "Achou sua fita!" } } },
  { "Fugiu",               LCD_FUGIU,    0, 1, { { "", "" } },                              { { "[<] >", "Voce fugiu" } } },
  { "Final do jogo",       LCD_FIM,      0, 5, { { "CHEFE VENCIDO!", "+2200XP +1100S$" } }, { { "FIM DO LADO A", "OK: novo jogo" } } },
  // daqui para baixo são as que ficam rodando sozinhas (anim = LCD_NADA; valor diz qual)
  { "Coracao: sala segura",    LCD_NADA, 0, 1, { { "", "" } }, { { "[<] >", "Luz piscando" } } },
  { "Coracao: monstro perto",  LCD_NADA, 1, 1, { { "", "" } }, { { "[<] >", "Luz piscando" } } },
  { "Coracao: chefe perto",    LCD_NADA, 2, 1, { { "", "" } }, { { "[<] >", "Luz piscando" } } },
  { "Sussurro",                LCD_NADA, 3, 2, { { "", "" } }, { { "[<] >", "Luz piscando" } } },
  { "Fim da fita, parado",     LCD_NADA, 4, 1, { { "", "" } }, { { "", "" } } },
  { "Sem sinal",               LCD_NADA, 5, 1, { { "", "" } }, { { "", "" } } }
};
const int QTD_CENAS = sizeof(CENAS) / sizeof(CENAS[0]);

Lcd lcd;
int atual = 0;
uint32_t comecou = 0;

void mostrarCena(int qual) {
  atual = (qual + QTD_CENAS) % QTD_CENAS;
  const Cena& c = CENAS[atual];
  lcdE.antes = c.antes;
  lcdE.agora = c.agora;
  lcdE.area = c.area;
  lcdE.perigo = min((int)c.valor, 2);
  comecou = millis();
  comecarAnimacao(c.anim, c.valor);
  Serial.printf("%2d/%d  %s\n", atual + 1, QTD_CENAS, c.nome);
}

// true só na hora em que o botão desce
bool apertou(uint8_t pino) {
  static bool antes[49];
  static uint32_t mudou[49];
  bool agora = digitalRead(pino) == LOW;
  if (agora == antes[pino] || millis() - mudou[pino] < 30) return false;
  mudou[pino] = millis();
  antes[pino] = agora;
  return agora;
}

void setup() {
  Serial.begin(115200);
  delay(800);
  pinMode(BTN_CIMA, INPUT_PULLUP);
  pinMode(BTN_BAIXO, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  Wire.begin(I2C_SDA, I2C_SCL);
  prepararFonte();
  if (lcd.comecar()) Serial.printf("LCD OK no endereco 0x%02X\n", lcd.onde());
  else Serial.println("LCD nao encontrado: confira SDA 8, SCL 9, 5V e GND");
  mostrarCena(0);
}

void loop() {
  static Quadro q;
  static uint32_t ultimoQuadro = 0;
  if (apertou(BTN_CIMA)) mostrarCena(atual - 1);
  if (apertou(BTN_BAIXO)) mostrarCena(atual + 1);
  if (apertou(BTN_OK)) mostrarCena(atual);

  const Cena& c = CENAS[atual];
  uint32_t ms = millis() - comecou;
  uint32_t dura = c.anim ? ANIMACOES[c.anim].dura + 1500 : c.valor == 3 ? 1350 : 3800;
  if (ms > dura) {
    mostrarCena(atual + 1);
    return;
  }

  lcd.cuidar();
  if (!lcd.livre() || millis() - ultimoQuadro < 55) return;
  ultimoQuadro = millis();
  q.limpa();
  if (c.anim && animando()) ANIMACOES[c.anim].desenha(q, ms);
  else if (c.anim) textos(q, lcdE.agora);
  else if (c.valor <= 2) coracao(q, ms);
  else if (c.valor == 3) sussurro(q, ms, 0);
  else if (c.valor == 4) fitaParada(q, ms);
  else semSinal(q, ms);
  lcd.mostrar(q);
}
