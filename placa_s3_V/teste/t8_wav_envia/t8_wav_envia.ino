// ============================================================================
// RUÍDO — uma MIXTAPE de terror
// TESTE 8 · AMP (Placa V) LÊ O WAV DO SD E MANDA PELO FIO PARA A CAIXA
// Grave junto com o placa_devkit/teste/t8_wav_toca na CAIXA.
//
// Como funciona:
//   1. O AMP lê o WAV do cartão (/som/teste_leve.wav ou /som/teste.wav).
//   2. Converte para 22 kHz MONO 16 bits, porque o fio não aguenta o som original:
//        teste.wav (44,1 kHz estéreo) = 176 KB/s · o fio a 921600 baud = 92 KB/s
//        convertido (22 kHz mono)     =  44 KB/s → sobra metade do fio
//   3. Manda em pedaços de 512 bytes. A CAIXA só pede o próximo pedaço quando
//      tem espaço na memória dela (um "C" por pedaço), então ninguém atropela ninguém.
//
// LIGAÇÃO (a mesma do teste 7):
//   AMP GPIO 39 (TX) ---> CAIXA GPIO 16 (RX2)
//   AMP GPIO 40 (RX) <--- CAIXA GPIO 17 (TX2)
//   AMP GND ------------- CAIXA GND
//   SD no AMP (SPI só dele): SCK 15 · MOSI 16 · MISO 13 · CS 14
//
// Monitor Serial do AMP (115200):
//   1 = toca /som/teste_leve.wav    2 = toca /som/teste.wav    3 = toca /som/musica.wav    s = para
//   + / - = volume na CAIXA          i = situação               h = ajuda
//
// Arduino IDE: ESP32S3 Dev Module · Flash 16MB · PSRAM OPI · USB CDC On Boot Enabled
// ============================================================================

#include <SPI.h>
#include <SD.h>
SPIClass spiSD(HSPI);        // barramento SPI só do cartão SD

// --- MATRIZ DE PINOS DA PLACA V ---------------------------------------------
#define SD_SCK     15   // SD num SPI só dele (SPI3), separado das telas
#define SD_MOSI    16
#define SD_MISO    13
#define SD_CS      14
#define T20_CS     10     // telas fora do SPI neste teste
#define T09_CS      6
#define LED_PLACA  48
#define UART_TX    39     // vai no RX2 (16) da CAIXA
#define UART_RX    40     // vem do TX2 (17) da CAIXA
#define UART_BAUD  921600 // tem que ser igual na CAIXA

// --- PROTOCOLO (igual nas duas placas) --------------------------------------
// quadro: A5 5A | tipo | número | tamanho (2 bytes) | dados | verificação (XOR)
#define T_SOM     0x01    // dados = amostras 16 bits mono
#define T_INICIO  0x02    // dados = taxa em Hz (4 bytes)
#define T_FIM     0x03    // acabou o arquivo: a CAIXA toca o que sobrou
#define T_VOLUME  0x04    // dados = 0 a 10
#define T_PARAR   0x05    // para na hora
#define PEDACO    512     // bytes de som por quadro (256 amostras)

File wav;
bool tocando = false;
uint32_t bytesRestantes = 0, taxaArquivo = 0, taxaSaida = 0;
uint16_t canais = 0;
uint8_t juntar = 1;              // 2 = junta 2 amostras em 1 (44,1 kHz -> 22 kHz)
int creditos = 0;                // pedaços que a CAIXA já pediu
uint8_t numero = 0;
int volume = 7;
uint32_t pedacosEnviados = 0, bytesEnviados = 0, tamanhoTotal = 0;
uint32_t tInicio = 0;

void led(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(LED_PLACA, r, g, b); }

void enviarQuadro(uint8_t tipo, const uint8_t* dados, uint16_t n) {
  uint8_t cab[6] = { 0xA5, 0x5A, tipo, numero++, (uint8_t)(n & 0xFF), (uint8_t)(n >> 8) };
  uint8_t soma = cab[2] ^ cab[3] ^ cab[4] ^ cab[5];
  for (uint16_t i = 0; i < n; i++) soma ^= dados[i];
  Serial1.write(cab, 6);
  if (n) Serial1.write(dados, n);
  Serial1.write(soma);
}

void enviarVolume() { uint8_t v = volume; enviarQuadro(T_VOLUME, &v, 1); }

// ---------------------------------------------------------------------- WAV
uint32_t ler32(File& f) { uint8_t b[4]; f.read(b, 4); return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24); }
uint16_t ler16(File& f) { uint8_t b[2]; f.read(b, 2); return b[0] | (b[1] << 8); }

void parar(bool avisarCaixa) {
  if (wav) wav.close();
  if (tocando && avisarCaixa) enviarQuadro(T_PARAR, nullptr, 0);
  tocando = false;
  led(0, 40, 0);
}

void iniciar(const char* caminho) {
  parar(true);
  wav = SD.open(caminho, FILE_READ);
  if (!wav) { Serial.printf("> Não achei %s no cartão\n", caminho); return; }

  char id[5] = {0}, tipo[5] = {0};
  wav.read((uint8_t*)id, 4); ler32(wav); wav.read((uint8_t*)tipo, 4);
  if (strcmp(id, "RIFF") || strcmp(tipo, "WAVE")) { Serial.println("> Não é um arquivo WAV"); wav.close(); return; }

  uint16_t formato = 0, bits = 0;
  bytesRestantes = 0;
  while (wav.available()) {                        // procura os blocos "fmt " e "data"
    char bloco[5] = {0};
    wav.read((uint8_t*)bloco, 4);
    uint32_t tam = ler32(wav);
    if (!strcmp(bloco, "fmt ")) {
      formato = ler16(wav); canais = ler16(wav); taxaArquivo = ler32(wav);
      ler32(wav); ler16(wav); bits = ler16(wav);
      if (tam > 16) wav.seek(wav.position() + (tam - 16));
    } else if (!strcmp(bloco, "data")) {
      bytesRestantes = tam;
      break;
    } else {
      wav.seek(wav.position() + tam + (tam & 1));
    }
  }
  if (formato != 1 || bits != 16 || canais < 1 || canais > 2 || bytesRestantes == 0) {
    Serial.println("> Formato não suportado: use WAV PCM 16 bits (mono ou estéreo)");
    wav.close();
    return;
  }

  juntar = taxaArquivo > 32000 ? 2 : 1;
  taxaSaida = taxaArquivo / juntar;
  tamanhoTotal = bytesRestantes;
  pedacosEnviados = bytesEnviados = 0;
  creditos = 0;                                    // a CAIXA pede de novo depois do INÍCIO
  tInicio = millis();

  Serial.printf("> %s: %lu Hz, %s → enviando a %lu Hz mono\n", caminho, (unsigned long)taxaArquivo,
                canais == 2 ? "estéreo" : "mono", (unsigned long)taxaSaida);
  uint8_t t[4] = { (uint8_t)taxaSaida, (uint8_t)(taxaSaida >> 8), (uint8_t)(taxaSaida >> 16), (uint8_t)(taxaSaida >> 24) };
  enviarQuadro(T_INICIO, t, 4);
  enviarVolume();
  tocando = true;
  led(0, 0, 40);
}

// lê do SD e manda um pedaço de 256 amostras mono
void enviarPedaco() {
  static int16_t entrada[256 * 2 * 2];             // até 256 saídas x 2 juntadas x 2 canais
  static int16_t saida[256];
  const uint32_t bytesPorQuadro = canais * 2;
  uint32_t pedir = 256UL * juntar * bytesPorQuadro;
  if (pedir > bytesRestantes) pedir = bytesRestantes - (bytesRestantes % (bytesPorQuadro * juntar));

  size_t lidos = pedir ? wav.read((uint8_t*)entrada, pedir) : 0;
  if (lidos == 0) {
    enviarQuadro(T_FIM, nullptr, 0);
    uint32_t ms = millis() - tInicio;
    Serial.printf("> Fim do arquivo: %lu pedaços em %.1f s\n", (unsigned long)pedacosEnviados, ms / 1000.0f);
    tocando = false;                               // a CAIXA ainda toca o que guardou
    wav.close();
    led(0, 40, 0);
    return;
  }
  bytesRestantes -= lidos;

  uint32_t quadrosLidos = lidos / bytesPorQuadro;
  uint32_t n = quadrosLidos / juntar;
  for (uint32_t i = 0; i < n; i++) {               // média dos canais e das amostras juntadas
    int32_t soma = 0;
    for (uint8_t j = 0; j < juntar; j++)
      for (uint8_t c = 0; c < canais; c++)
        soma += entrada[(i * juntar + j) * canais + c];
    saida[i] = (int16_t)(soma / (juntar * canais));
  }
  enviarQuadro(T_SOM, (uint8_t*)saida, n * 2);
  pedacosEnviados++;
  bytesEnviados += n * 2;
}

// ----------------------------------------------------------------------------
void situacao() {
  if (!tamanhoTotal) { Serial.println("> Nada tocado ainda (1 ou 2)"); return; }
  float s = (millis() - tInicio) / 1000.0f;
  Serial.printf("> %s · %lu%% do arquivo · enviando %.1f KB/s (precisa de %.1f) · créditos esperando %d\n",
                tocando ? "enviando" : "parado",
                (unsigned long)((tamanhoTotal - bytesRestantes) * 100ULL / tamanhoTotal),
                s > 0 ? bytesEnviados / 1000.0f / s : 0.0f, taxaSaida * 2 / 1000.0f, creditos);
}

void ajuda() {
  Serial.println();
  Serial.println("1 = /som/teste_leve.wav   2 = /som/teste.wav   3 = /som/musica.wav   s = parar");
  Serial.println("+ / - = volume na CAIXA   i = situação   h = ajuda");
  Serial.printf ("Volume: %d/10\n", volume);
}

void setup() {
  Serial.begin(115200);
  delay(1200);
  pinMode(T20_CS, OUTPUT); digitalWrite(T20_CS, HIGH);
  pinMode(T09_CS, OUTPUT); digitalWrite(T09_CS, HIGH);
  led(0, 0, 40);

  Serial.println("\n===== TESTE 8 · AMP ENVIA O WAV PELO FIO =====");
  Serial1.setTxBufferSize(4096);
  Serial1.begin(UART_BAUD, SERIAL_8N1, UART_RX, UART_TX);
  Serial.printf("UART: TX %d -> RX2 16 | RX %d <- TX2 17 | %d baud\n", UART_TX, UART_RX, UART_BAUD);

  spiSD.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  bool sdOk = false;
  const uint32_t freqs[] = { 20000000, 10000000, 4000000 };
  for (uint32_t f : freqs) {
    if (SD.begin(SD_CS, spiSD, f)) { sdOk = true; Serial.printf("SD: OK a %lu MHz\n", (unsigned long)(f / 1000000)); break; }
    SD.end();
  }
  if (!sdOk) { Serial.println("SD: não montou. Confira o cartão e os fios."); led(40, 0, 0); }
  else {
    Serial.printf("/som/teste_leve.wav: %s\n", SD.exists("/som/teste_leve.wav") ? "encontrado" : "NÃO encontrado");
    Serial.printf("/som/teste.wav:      %s\n", SD.exists("/som/teste.wav") ? "encontrado" : "NÃO encontrado");
    Serial.printf("/som/musica.wav:     %s\n", SD.exists("/som/musica.wav") ? "encontrado" : "NÃO encontrado");
    led(0, 40, 0);
  }
  ajuda();
}

void loop() {
  while (Serial1.available()) {                    // a CAIXA pede pedaços com "C"
    if (Serial1.read() == 'C') creditos++;
  }

  if (tocando && creditos > 0) { creditos--; enviarPedaco(); }

  static uint32_t ultimo = 0;
  if (tocando && millis() - ultimo >= 2000) { ultimo = millis(); situacao(); }

  if (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case '1': iniciar("/som/teste_leve.wav"); break;
      case '2': iniciar("/som/teste.wav"); break;
      case '3': iniciar("/som/musica.wav"); break;
      case 's': parar(true); Serial.println("> Parado"); break;
      case '+': if (volume < 10) volume++; enviarVolume(); Serial.printf("> Volume: %d/10\n", volume); break;
      case '-': if (volume > 0) volume--;  enviarVolume(); Serial.printf("> Volume: %d/10\n", volume); break;
      case 'i': situacao(); break;
      case '\n': case '\r': break;
      default: ajuda();
    }
  }
}
