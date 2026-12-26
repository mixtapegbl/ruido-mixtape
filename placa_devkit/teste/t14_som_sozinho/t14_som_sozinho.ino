// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 14 · CAIXA (DevKit V1): SOM SOZINHO
// Não precisa do AMP, do cartão SD nem do Wi-Fi: a própria placa cria a música.
// É só gravar. Ela confere tudo, acende o verde e começa a tocar.
//
// LIGAÇÃO (a mesma do jogo):
//   UDA1334A: BCLK 27 · WSEL 14 · DIN 13 · VIN 3V3 · GND
//   LED RGB de ânodo comum: R 25 · G 33 · B 32 · comum no 3V3
//   Comece com o volume do amplificador BAIXO.
//
// O QUE O LED DIZ:
//   branco            ligou e está conferindo
//   verde             tudo certo, em silêncio
//   azul ciano        tocando
//   vermelho piscando deu erro (1 vez: memória · 2 vezes: saída de som ·
//                     3 vezes: música com erro · 4 vezes: o som travou)
//
// Botão BOOT da placa: troca o som (música, tom puro, efeitos)
// Monitor Serial (115200): + / - volume   n próximo som   p pausa
//                          c troca ciano por azul   i situação
//
// Arduino IDE: placa "ESP32 Dev Module"
// ============================================================================

#include <ESP_I2S.h>

#define I2S_BCLK 27
#define I2S_WSEL 14
#define I2S_DIN 13
#define LED_R 25
#define LED_G 33
#define LED_B 32
#define BOTAO_BOOT 0

#define TAXA 22050        // a mesma taxa das músicas do jogo
#define AMOSTRAS 256      // amostras geradas por vez
#define PAUSA_MS 3000     // silêncio (verde) entre um som e outro

I2SClass i2s;

// ---------------------------------------------------------------- SINTETIZADOR
enum Onda : uint8_t { PULSO, TRIANGULO, SENO, CHIADO };

struct Voz {
  Onda onda;
  uint32_t fase;
  uint32_t passo;
  float volume;       // 0 a 1
  float queda;        // quanto o volume cai a cada quadro (60 por segundo)
  uint16_t sorteio;
};

Voz melodia = { PULSO, 0, 0, 0, 0.965f, 0x7FFF };
Voz baixo = { TRIANGULO, 0, 0, 0, 0.985f, 0x7FFF };
Voz batida = { CHIADO, 0, 0, 0, 0.70f, 0x7FFF };

uint32_t passoDaNota(int nota) {
  float freq = 440.0f * powf(2.0f, (nota - 69) / 12.0f);
  return (uint32_t)(freq * 4294967296.0f / TAXA);
}

void tocarNota(Voz& v, int nota, float volume) {
  v.passo = passoDaNota(nota);
  v.volume = volume;
}

float amostraDaVoz(Voz& v) {
  if (v.volume < 0.002f) return 0;
  uint32_t antes = v.fase;
  v.fase += v.passo;
  float posicao = v.fase / 4294967296.0f;
  float s = 0;
  if (v.onda == PULSO) s = posicao < 0.25f ? 0.7f : -0.7f;
  if (v.onda == TRIANGULO) s = posicao < 0.5f ? posicao * 4 - 1 : 3 - posicao * 4;
  if (v.onda == SENO) s = sinf(posicao * 6.2831853f);
  if (v.onda == CHIADO) {
    if (v.fase < antes) {
      uint16_t bit = (v.sorteio ^ (v.sorteio >> 1)) & 1;
      v.sorteio = (v.sorteio >> 1) | (bit << 14);
    }
    s = (v.sorteio & 1) ? 0.8f : -0.8f;
  }
  return s * v.volume;
}

// ---------------------------------------------------------------- SONS
// Notas em número MIDI (69 = lá de 440 Hz). 0 = deixa a nota anterior soar.
#define PASSOS 64
#define QUADROS_POR_PASSO 8

const uint8_t MELODIA[PASSOS] = {
  69, 0, 0, 72, 0, 0, 76, 0, 75, 0, 76, 0, 72, 0, 0, 0,
  69, 0, 0, 72, 0, 0, 77, 0, 76, 0, 72, 0, 68, 0, 0, 0,
  74, 0, 0, 77, 0, 0, 81, 0, 80, 0, 77, 0, 74, 0, 0, 0,
  76, 0, 75, 0, 76, 0, 71, 0, 68, 0, 0, 0, 64, 0, 0, 0
};
const uint8_t BAIXO[4] = { 45, 41, 38, 40 };      // uma nota para cada compasso de 16 passos

const uint8_t EFEITOS[][4] = {
  { 83, 88, 0, 0 },         // moeda
  { 55, 49, 43, 0 },        // dano
  { 72, 76, 79, 84 }        // altar
};

enum Som : uint8_t { MUSICA, TOM, SONS_DO_JOGO, QUANTOS_SONS };
const char* NOMES[] = { "musica", "tom puro de 440 Hz", "efeitos: moeda, dano e altar" };
const uint16_t DURACAO[] = { PASSOS * QUADROS_POR_PASSO * 2, 180, 240 };   // em quadros de 1/60 s

volatile uint8_t somAtual = MUSICA;
volatile bool tocando = false;
volatile bool comecar = false;
volatile int volume = 4;                 // 0 a 10
volatile uint32_t blocosTocados = 0;     // sobe sem parar enquanto o som anda
uint32_t quadro = 0;

void calarVozes() {
  melodia.volume = 0;
  baixo.volume = 0;
  batida.volume = 0;
}

// chamada 60 vezes por segundo: decide que nota toca agora
void avancarSom() {
  if (!tocando) return;
  if (quadro >= DURACAO[somAtual]) {
    calarVozes();
    tocando = false;
    return;
  }

  melodia.volume *= melodia.queda;
  baixo.volume *= baixo.queda;
  batida.volume *= batida.queda;

  if (somAtual == MUSICA && quadro % QUADROS_POR_PASSO == 0) {
    int passo = (quadro / QUADROS_POR_PASSO) % PASSOS;
    if (MELODIA[passo]) tocarNota(melodia, MELODIA[passo], 0.30f);
    if (passo % 4 == 0) tocarNota(baixo, BAIXO[passo / 16] + (passo % 8 == 4 ? 12 : 0), 0.45f);
    if (passo % 8 == 4) tocarNota(batida, 115, 0.25f);
  }
  if (somAtual == TOM) {
    if (quadro == 0) tocarNota(melodia, 69, 0.5f);
    melodia.volume = 0.5f;
  }
  if (somAtual == SONS_DO_JOGO) {
    int efeito = quadro / 80;
    int dentro = quadro % 80;
    if (dentro % 6 == 0 && dentro / 6 < 4 && EFEITOS[efeito][dentro / 6]) {
      tocarNota(melodia, EFEITOS[efeito][dentro / 6], 0.45f);
    }
  }
  quadro++;
}

void gerarBloco(int16_t* saida) {
  static int contador = 0;
  for (int i = 0; i < AMOSTRAS; i++) {
    if (++contador >= TAXA / 60) {
      contador = 0;
      avancarSom();
    }
    float soma = tocando ? amostraDaVoz(melodia) + amostraDaVoz(baixo) + amostraDaVoz(batida) : 0;
    soma = soma * volume / 10;
    if (soma > 1) soma = 1;
    if (soma < -1) soma = -1;
    int16_t valor = soma * 30000;
    saida[i * 2] = valor;
    saida[i * 2 + 1] = valor;
  }
}

void tarefaAudio(void*) {
  static int16_t bloco[AMOSTRAS * 2];
  while (true) {
    if (comecar) {
      calarVozes();
      melodia.onda = somAtual == TOM ? SENO : PULSO;
      quadro = 0;
      tocando = true;
      comecar = false;
    }
    gerarBloco(bloco);
    if (i2s.write((uint8_t*)bloco, sizeof(bloco)) == sizeof(bloco)) blocosTocados++;
    else vTaskDelay(1);
  }
}

// ---------------------------------------------------------------- LED E ERROS
enum Erro : uint8_t { SEM_ERRO, ERRO_MEMORIA, ERRO_SAIDA, ERRO_MUSICA, ERRO_TRAVOU };
const char* TEXTO_ERRO[] = {
  "nenhum",
  "faltou memoria para o som",
  "a saida de som (I2S) nao iniciou",
  "a musica gravada no codigo tem nota errada",
  "o som travou no meio"
};
uint8_t erro = SEM_ERRO;
bool azulPuro = false;

void led(bool r, bool g, bool b) {
  digitalWrite(LED_R, !r);        // ânodo comum: LOW acende
  digitalWrite(LED_G, !g);
  digitalWrite(LED_B, !b);
}

void atualizarLed() {
  if (erro) {
    // pisca o número do erro e descansa 1 segundo
    uint32_t ciclo = millis() % (erro * 500 + 1000);
    led(ciclo < erro * 500 && ciclo % 500 < 250, 0, 0);
  } else if (tocando) {
    led(0, !azulPuro, 1);
  } else {
    led(0, 1, 0);
  }
}

void avisarErro(uint8_t qual) {
  erro = qual;
  Serial.printf("ERRO %d: %s\n", erro, TEXTO_ERRO[erro]);
}

bool musicaCerta() {
  for (int i = 0; i < PASSOS; i++) {
    if (MELODIA[i] != 0 && (MELODIA[i] < 24 || MELODIA[i] > 108)) return false;
  }
  return true;
}

// ---------------------------------------------------------------- CONTROLES
bool pausado = false;

void tocarSom(uint8_t qual) {
  tocando = false;
  somAtual = qual;
  pausado = false;
  comecar = true;
  Serial.printf("> Tocando: %s\n", NOMES[qual]);
}

void situacao() {
  Serial.printf("> %s · volume %d/10 · blocos tocados %lu · erro: %s\n",
                tocando ? "tocando" : pausado ? "pausado" : "em silencio",
                volume, (unsigned long)blocosTocados, TEXTO_ERRO[erro]);
}

void lerTeclado() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == '+' && volume < 10) volume = volume + 1;
  if (c == '-' && volume > 0) volume = volume - 1;
  if (c == '+' || c == '-') Serial.printf("> Volume: %d/10\n", volume);
  if (c == 'n') tocarSom((somAtual + 1) % QUANTOS_SONS);
  if (c == 'i') situacao();
  if (c == 'c') {
    azulPuro = !azulPuro;
    Serial.printf("> Cor de tocando: %s\n", azulPuro ? "azul" : "ciano");
  }
  if (c == 'p') {
    if (pausado) {
      tocarSom(somAtual);
    } else {
      pausado = true;
      tocando = false;
      Serial.println("> Pausado (p toca de novo)");
    }
  }
}

void lerBotao() {
  static bool antes = HIGH;
  static uint32_t ultimaTroca = 0;
  bool agora = digitalRead(BOTAO_BOOT);
  if (agora != antes && millis() - ultimaTroca > 50) {
    ultimaTroca = millis();
    antes = agora;
    if (agora == LOW) tocarSom((somAtual + 1) % QUANTOS_SONS);
  }
}

// ---------------------------------------------------------------- INÍCIO
void setup() {
  Serial.begin(115200);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(BOTAO_BOOT, INPUT_PULLUP);
  led(1, 1, 1);
  delay(800);
  Serial.println("\n===== TESTE 14 · CAIXA: SOM SOZINHO =====");

  if (!musicaCerta()) {
    avisarErro(ERRO_MUSICA);
    return;
  }
  Serial.println("[OK] musica");

  i2s.setPins(I2S_BCLK, I2S_WSEL, I2S_DIN);
  if (!i2s.begin(I2S_MODE_STD, TAXA, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    avisarErro(ERRO_SAIDA);
    return;
  }
  Serial.println("[OK] saida de som (BCLK 27, WSEL 14, DIN 13)");

  if (xTaskCreatePinnedToCore(tarefaAudio, "audio", 4096, nullptr, 5, nullptr, 1) != pdPASS) {
    avisarErro(ERRO_MEMORIA);
    return;
  }
  delay(300);
  if (blocosTocados == 0) {
    avisarErro(ERRO_TRAVOU);
    return;
  }
  Serial.println("[OK] som andando");
  Serial.println("LED verde = tudo certo. A musica comeca em 3 segundos.");
  Serial.println("Teclas: + / - volume   n proximo som   p pausa   c cor   i situacao");
}

void loop() {
  atualizarLed();
  if (erro) return;

  lerTeclado();
  lerBotao();

  // depois do silêncio, toca de novo sozinho
  static uint32_t silencioDesde = millis();
  if (tocando || comecar || pausado) silencioDesde = millis();
  else if (millis() - silencioDesde > PAUSA_MS) tocarSom(somAtual);

  // confere se o som continua andando
  static uint32_t blocosAntes = 0;
  static uint32_t conferidoEm = millis();
  if (millis() - conferidoEm > 1000) {
    if (blocosTocados == blocosAntes) avisarErro(ERRO_TRAVOU);
    blocosAntes = blocosTocados;
    conferidoEm = millis();
  }
  delay(5);
}
